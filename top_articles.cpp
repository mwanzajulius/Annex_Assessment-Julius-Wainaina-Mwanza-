#include <bits/stdc++.h>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// Callback to accumulate HTTP response data into a string
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* s) {
    s->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// Fetch a single page from the API and return parsed JSON
json fetchPage(int page) {
    CURL* curl = curl_easy_init();
    string response;

    string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    return json::parse(response);
}

vector<string> topArticles(int limit) {
    // ── Step 1: get total_pages from page 1 ──────────────────────────────────
    json first = fetchPage(1);
    int totalPages = first["total_pages"].get<int>();

    // ── Step 2: collect (num_comments, name) for every valid article ─────────
    struct Article {
        int    comments;
        string name;
    };
    vector<Article> articles;

    auto processPage = [&](const json& pageData) {
        for (const auto& item : pageData["data"]) {
            // Determine article name: prefer title, fall back to story_title
            string name;
            if (!item["title"].is_null()) {
                name = item["title"].get<string>();
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"].get<string>();
            } else {
                continue;  // skip articles with no usable name
            }

            int comments = 0;
            if (!item["num_comments"].is_null()) {
                comments = item["num_comments"].get<int>();
            }

            articles.push_back({comments, name});
        }
    };

    processPage(first);   // page 1 already fetched
    for (int p = 2; p <= totalPages; ++p) {
        processPage(fetchPage(p));
    }

    // ── Step 3: sort ─────────────────────────────────────────────────────────
    // Primary  : num_comments descending
    // Secondary: article name  descending (alphabetically)
    sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments) return a.comments > b.comments;
        return a.name > b.name;   // lexicographically descending
    });

    // ── Step 4: return top `limit` names ─────────────────────────────────────
    vector<string> result;
    for (int i = 0; i < min(limit, (int)articles.size()); ++i) {
        result.push_back(articles[i].name);
    }
    return result;
}

// ── Driver ───────────────────────────────────────────────────────────────────
int main() {
    int limit;
    cin >> limit;

    vector<string> top = topArticles(limit);
    for (const string& name : top) {
        cout << name << "\n";
    }
    return 0;
}