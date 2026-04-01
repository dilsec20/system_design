# Chapter 8: Indexes

**Asked in:** HSBC, Amazon, +1

## 📊 Visual Flowchart

![Database Indexes Flowchart](./images/indexes_flowchart.png)

## Indexes: 2 Notes

### Note 1: What is a Database Index?
An index is a data structure used by databases to quickly locate data without having to search every single row in a database table every time a table is accessed (Full Table Scan). It works exactly like the index at the back of a textbook: it associates a specific key (the searchable term) with a physical location (page number/row ID) where the rest of the information is found.

- **Creating an Index:** The database copies the indexed column and sorts it (usually using a B-Tree or Hash Table data structure).
- **Primary vs Secondary Indexes:** The Primary Key automatically creates a clustered index. A Secondary Index is created by the developer on columns frequently used in `WHERE`, `ORDER BY`, or `JOIN` clauses.

### Note 2: Trade-offs of Indexing
While indexes drastically speed up read operations (SELECTs), they come with a high cost:
- **Write Penalty:** Every time you `INSERT`, `UPDATE`, or `DELETE` a row, the database must not only update the main table but also mathematically rebalance and update *all* the associated index data structures (e.g., re-sorting the B-Tree).
- **Storage Cost:** Indexes take up physical disk space and require memory (RAM) to be effective.

---

## Interview Problems: 3 Problems

### Problem 1: When should you NOT use an Index on a column?
**Solution:**
You should avoid indexing in the following scenarios:
1. **Low Cardinality Columns:** A column with very few unique values (like `Gender` with only "Male" or "Female", or `Status` with "Active/Inactive"). The database optimizer will realize the index is useless and simply do a full table scan anyway.
2. **Small Tables:** If a table only has 100 rows, scanning the entire table is faster than reading the index and then looking up the rows.
3. **Write-Heavy Tables:** Tables that experience massive volumes of inserts/updates (like logging or audit tables) will suffer massive performance degradation if heavily indexed.

### Problem 2: Explain the difference between a Hash Index and a B-Tree Index.
**Solution:**
- **Hash Index:** Uses a hash table. It is incredibly fast ($O(1)$) for exact equality lookups (e.g., `WHERE user_id = 99`). However, it performs horribly (or not at all) on range queries (`WHERE age > 20 AND age < 30`) because data is not sorted sequentially.
- **B-Tree Index:** Data is stored in a balanced tree structure that keeps data sorted and allows for highly efficient search, sequential access, and range queries ($O(\log N)$). Because it supports range queries (>, <, BETWEEN) and ordering (`ORDER BY`), it is the default standard for almost all RDBMS indexes.

### Problem 3: What is a Covering Index and why is it beneficial?
**Solution:**
When you query the database using an index, the DB uses the index to find the row IDs, then does an expensive "disk lookup" to fetch the rest of the actual row data.
A **Covering Index** includes *all* the columns that your query specifically requests. 
For example, if you frequently run `SELECT name, age FROM users WHERE email='x'`, and you create an index on `(email, name, age)`, the database can satisfy the entire query just by reading the index data structure itself. It never has to go back to the main disk storage to fetch the row data, drastically cutting down I/O operations and latency.
