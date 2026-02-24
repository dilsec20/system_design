# Design a Web Crawler (Googlebot)

**Frequently Asked at:** Google, Amazon, Microsoft, LinkedIn

---

## 1. Requirements Clarification

### Functional
- Given a list of "seed" URLs, the crawler should:
  1. Download the HTML content of each URL.
  2. Parse the HTML to extract all hyperlinks.
  3. Add the new URLs to a queue for further crawling.
  4. Store the downloaded content for later indexing (by Google Search).
- Handle politeness (don't DDoS a website).
- Detect and avoid infinite loops and duplicate URLs.

### Non-Functional
- **Scale:** Crawl 1 Billion pages per day.
- **Robustness:** Handle malformed HTML, timeouts, and server errors gracefully.
- **Politeness:** Respect `robots.txt` and apply delays between requests to the same domain.
- **Extensibility:** Easy to add new modules (e.g., image extraction, JavaScript rendering).

---

## 2. Capacity Estimation

| Metric | Value |
|---|---|
| Pages to crawl | 1B / day |
| Average page size | 500 KB |
| Storage per day | 1B * 500KB = **500 TB/day** |
| QPS (URLs to fetch) | 1B / 86400 ≈ **~12,000 QPS** |

---

## 3. High-Level Architecture

```
[Seed URLs]
   │
   ▼
[URL Frontier (Priority Queue)]  ◄──── New URLs discovered
   │
   ▼
[Worker Nodes (Fetcher Cluster)]
   │  HTTP GET request to the website
   │
   ├──► [DNS Resolver Cache]  (Avoid hitting DNS for every request)
   │
   ▼
[HTML Content]
   │
   ├──► [Content Storage: S3 / HDFS] (Store raw HTML for later indexing)
   │
   ├──► [HTML Parser: Extract Links]
   │         │
   │         ▼
   │    [URL Filter]
   │    - Remove duplicates (Bloom Filter)
   │    - Remove blacklisted domains
   │    - Normalize URLs (strip #fragments, trailing slashes)
   │         │
   │         ▼
   │    [URL Frontier] ◄── (Feed new URLs back into the queue!)
   │
   └──► [Content Deduplication]
         - Compute SimHash / MinHash fingerprint
         - Check if near-identical content already crawled
         - If duplicate, discard (avoids storing the same article hosted on 50 mirror sites)
```

---

## 4. Critical Components Deep Dive

### URL Frontier (The Smart Queue)
This is NOT a simple FIFO queue. It has two sub-modules:

**a) Politeness Module (Back Queue):**
- Ensures that the crawler does NOT hit `amazon.com` 10,000 times per second (that would be a DDoS attack!).
- Maintains one queue PER DOMAIN. Each domain queue has a minimum delay (e.g., 1 request per second to amazon.com).
- Reads `robots.txt` to discover which paths are forbidden.

**b) Priority Module (Front Queue):**
- Not all URLs are equally valuable. `https://cnn.com/breaking-news` is more valuable than `https://obscure-blog.com/page/37`.
- URLs are scored by: Domain authority, PageRank, freshness (how recently it was last crawled).

### Duplicate URL Detection: Bloom Filter
Before adding a new discovered URL to the Frontier, you must check: "Have I already crawled this URL?"

Keeping 10 billion URLs in a `HashSet` requires ~500GB of RAM. Impractical.

A **Bloom Filter** is a probabilistic data structure that uses only **1GB of RAM** to track 10B URLs:
- If the Bloom Filter says **"Not Seen"** → Definitely new. Add to Frontier.
- If the Bloom Filter says **"Seen"** → Probably already crawled (tiny false positive chance ~1%). Skip.

```cpp
// Pseudocode for Bloom Filter-based dedup
class URLDeduplicator {
    BloomFilter bloomFilter(10'000'000'000, 0.01); // 10B capacity, 1% FP rate
    
    bool is_new_url(const string& url) {
        if (bloomFilter.might_contain(url)) {
            return false; // Probably already seen
        }
        bloomFilter.add(url);
        return true; // Definitely new
    }
};
```

### Content Deduplication: SimHash
Many websites syndicate the same article. Even if the URLs are different, the content is identical. You need to detect near-duplicate content.

**SimHash** generates a fingerprint (64-bit hash) of the page's text content. If two pages have SimHash values that differ by only 3 bits (Hamming Distance ≤ 3), they are considered near-duplicates and discarded.

---

## 5. Handling JavaScript-Rendered Pages (SPAs)

Modern websites (React, Angular) don't serve HTML content directly. The server sends a blank `<div id="root">` and JavaScript renders the content in the browser.

A simple HTTP GET request will download an empty HTML page!

**Solution: Headless Browser Rendering.**
Run a headless Chrome instance (Puppeteer/Playwright) on the worker node. It loads the page, executes all JavaScript, waits for the DOM to render, then extracts the final HTML.

This is **extremely slow and resource-intensive**. Only use it for URLs detected as SPAs.

---

## 6. Crawler Trap Detection

Some websites intentionally or accidentally create infinite loops:
- `example.com/page/1` → links to `example.com/page/2` → links to `example.com/page/3` → ... → `example.com/page/999999999`
- Calendar pages: `site.com/calendar/2025/01/01` → `site.com/calendar/2025/01/02` → ... infinitely.

**Solution:**
1. **Max Depth Limit:** Stop crawling any URL tree deeper than 15 levels.
2. **URL Pattern Detection:** If a domain keeps generating URLs that only differ by a number, flag it as a trap.
3. **Per-Domain Page Limit:** "Max 10,000 pages from any single domain."

---

## 7. Key Interview Talking Points

1. **URL Frontier is the heart** of the system. Always discuss Politeness + Priority.
2. **Bloom Filter** is the standard answer for large-scale URL deduplication. Mention it explicitly.
3. **`robots.txt` compliance** is not optional. Mention it early to show ethical awareness.
4. **Distinguish URL dedup from Content dedup.** Two different URLs can have the same content (syndication/mirror sites).
5. **Extensibility:** Frame the crawler as a pipeline. New stages (image extraction, sentiment analysis, language detection) can be plugged in as independent modules.
