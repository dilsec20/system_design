# Chapter 15: CDN (Content Delivery Network)

**Asked in:** Amazon, Amazon, +1

## 📊 Visual Flowchart

![CDN Flowchart](./images/cdn_flowchart.png)

## CDN: 2 Notes

### Note 1: What is a CDN?
A Content Delivery Network (CDN) is a geographically distributed network of proxy servers and their data centers. The goal is to provide high availability and high performance by distributing the service spatially relative to end-users.
If your main server (Origin) is in New York, a user in Tokyo will experience 250ms of latency just waiting for light to travel through fiber optic cables.
A CDN solves this by caching your static assets (HTML, CSS, JS, Images, Videos) on an "Edge Server" located locally in Tokyo. The Tokyo user downloads the 5MB image from the Tokyo Edge Server in 15ms instead of fetching it from New York.

### Note 2: Push vs Pull CDNs
- **Push CDN:** You (the developer) are entirely responsible for uploading your assets directly to the CDN. When you upload a new profile picture, you PUSH it to the CDN. 
  - *Best for:* Large files that don't change often, or systems with low traffic where you want strict control.
- **Pull CDN:** The CDN acts dynamically. When a user requests an image, the Edge Server checks its cache. If it misses, the CDN itself PULLS the image from your Origin Server, caches it, and serves it to the user. All subsequent users get the cached version.
  - *Best for:* High-traffic sites with thousands of dynamic tiny assets. 

---

## Interview Problems: 2 Problems

### Problem 1: How do you invalidate or update a file on a CDN without waiting for the TTL (Time To Live) to expire?
**Solution:**
Two main strategies:
1. **Cache Invalidation API:** Most CDNs (like Cloudflare or CloudFront) provide an API to forcefully purge a specific URL or wildcard path from all Edge Servers globally. This can be slow (taking minutes to propagate globally) and expensive.
2. **Object Versioning (Cache Busting):** The significantly better approach. You never update an existing file (like `logo.png`). Instead, your build pipeline generates a unique hash based on the file contents (e.g., `logo_v2.png` or `logo.png?v=98765`). When you deploy your new HTML, it links to this brand-new URL. The CDN sees it as a completely new request, pulls it from the origin, and immediately serves the fresh asset.

### Problem 2: Can you cache dynamic REST API responses (like `/api/v1/user/settings`) on a CDN?
**Solution:**
Yes, this is an advanced pattern (Dynamic Site Acceleration). You can configure a CDN to cache standard JSON API responses.
You must be incredibly careful to use proper HTTP `Cache-Control` headers. If the API response relies on cookies or the user's `Authorization` header, the CDN must be configured to use those headers as part of the "Cache Key" (so User A doesn't accidentally receive User B's cached private settings).
For highly personalized data that changes constantly (like a shopping cart), you should explicitly set `Cache-Control: no-store` to bypass the CDN entirely.
