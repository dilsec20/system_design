# Design Google Maps / Proximity Service (Yelp, Uber Nearby)

**Frequently Asked at:** Google, Uber, Lyft, Yelp, DoorDash, Grab

---

## 1. Requirements Clarification

### Functional
- **Proximity Search:** Given a user's location (lat/long) and a radius, return all nearby businesses/POIs (Points of Interest).
- Users can view business details (name, photos, reviews, hours).
- Business owners can add/update/delete their business listing.

### Non-Functional
- **Low Latency:** Search results must return in < 100ms.
- **High Availability:** The search must always work.
- **Scale:** 200M businesses, 1B queries/day.
- Writes are rare (businesses don't update location often). **Read-Heavy (1000:1)**.

---

## 2. The Core Problem: Geospatial Indexing

You **CANNOT** query a SQL database with:
```sql
SELECT * FROM businesses 
WHERE lat BETWEEN 37.7 AND 37.8 AND long BETWEEN -122.5 AND -122.4;
```
This is a **full table scan** on 200M rows—impossibly slow.

You need a **Geospatial Index** that allows rapid spatial lookups.

---

## 3. Solution 1: Geohashing

### How it Works
Geohash converts a 2D coordinate (lat, long) into a 1D string.

| Geohash | Area Covered |
|---|---|
| `9q` | Entire San Francisco Bay Area |
| `9q8y` | A neighborhood |
| `9q8yyk` | A city block |
| `9q8yyk8` | A single building |

The longer the string, the more precise the location. Nearby locations **share a common prefix**.

### Database Implementation
```sql
CREATE TABLE businesses (
    business_id BIGINT PRIMARY KEY,
    name VARCHAR(255),
    latitude DOUBLE,
    longitude DOUBLE,
    geohash VARCHAR(12),
    INDEX idx_geohash (geohash)
);

-- Find all businesses near a location:
-- 1. Compute the geohash of user's location (e.g., '9q8yyk')
-- 2. Query ALL businesses with the same geohash prefix
SELECT * FROM businesses WHERE geohash LIKE '9q8yyk%';
```

### Edge Case: Boundary Problem
Two restaurants on opposite sides of a street might have completely different geohash prefixes because they fall into different grid squares. **Fix:** Always also query the 8 neighboring geohash cells!

```cpp
// Pseudocode for Nearby Search
vector<string> cells_to_query = {
    user_geohash,
    neighbor_north, neighbor_south, neighbor_east, neighbor_west,
    neighbor_NE, neighbor_NW, neighbor_SE, neighbor_SW
};

for (auto& cell : cells_to_query) {
    results += db.query("SELECT * FROM businesses WHERE geohash LIKE ?", cell + "%");
}
// Filter out results actually beyond desired radius using Haversine distance
```

---

## 4. Solution 2: QuadTree (In-Memory Spatial Index)

### How it Works
Imagine the entire world map inside a single rectangle. Recursively divide it into 4 quadrants. Keep subdividing any quadrant that contains more than N businesses (e.g., N=100).

Result: Dense areas (like Manhattan) are deeply subdivided into tiny cells. Sparse areas (like the Sahara Desert) remain as one large cell.

### Structure (Pseudocode)
```cpp
struct QuadTreeNode {
    // Boundaries of this node
    double top_lat, bottom_lat, left_long, right_long;
    
    // If this is a LEAF node, it holds the businesses directly
    vector<Business> businesses; // max 100
    
    // If this is an INTERNAL node, it has 4 children
    QuadTreeNode* NW = nullptr;
    QuadTreeNode* NE = nullptr;
    QuadTreeNode* SW = nullptr;
    QuadTreeNode* SE = nullptr;
    
    bool is_leaf() { return NW == nullptr; }
    
    void insert(Business b) {
        if (is_leaf() && businesses.size() < 100) {
            businesses.push_back(b);
        } else {
            // Subdivide into 4 children and redistribute
            subdivide();
            // Insert into the correct child quadrant based on lat/long
        }
    }
    
    vector<Business> search(double lat, double lng, double radius) {
        // Traverse the tree, only descending into quadrants that overlap the search circle
    }
};
```

### QuadTree vs Geohash

| Feature | Geohash | QuadTree |
|---|---|---|
| Storage | Database column + B-Tree Index | In-Memory Tree |
| Complexity | Simple to implement | More complex |
| Dynamic Updates | Easy (just update the row) | Must rebuild/rebalance tree |
| Best For | Database-backed searches | In-memory real-time searches (Uber driver locations) |

---

## 5. High-Level Architecture

```
User App (lat, long, radius)
   │
   ▼
[API Gateway + LB]
   │
   ├──► [Location Service] ──► [Redis Cache (Geohash → Business IDs)]
   │         │
   │         └──► [Business DB (MySQL, Sharded by geohash prefix)]
   │
   ├──► [Business Service] ──► [Business DB (Full Details)]
   │
   └──► [Review Service] ──► [Reviews DB (Cassandra)]

[Offline Pipeline]
   QuadTree Builder (runs nightly on entire dataset, serializes to S3)
   ──► Loaded into memory by Location Service replicas on startup
```

---

## 6. Key Interview Talking Points

1. **Geohash is the go-to for database-backed search.** It's simple, effective, and uses standard B-Tree indexes.
2. **QuadTree is the go-to for in-memory, rapidly changing data** (like Uber tracking 1M active drivers every 3 seconds).
3. **Always mention the Boundary Problem** with geohashing and how querying 9 cells solves it.
4. **Caching is critical.** The businesses in a geohash cell rarely change. Cache the results of `geohash → [business_ids]` in Redis with a 1-hour TTL.
5. **Mention the Haversine Formula** for calculating the actual distance between two lat/long coordinates on a sphere (Earth).
