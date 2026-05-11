#include <vector>
#include <string>
#include <cpr/cpr.h> //Install this library to make HTTP requests: since i'm using arch based linux, i can install it using: yay -S cpr --mflags "--nocheck"
#include <nlohmann/json.hpp> //Install this library to parse JSON responses: since i'm using arch based linux, i can install it using: yay -S nlohmann-json
#include <iostream>
#include <algorithm>

/* 
    INSTRUCTIONS:
    INSTALL the required libraries (cpr and nlohmann-json) using your package manager or by following the instructions on their respective GitHub repositories.
     - For cpr:
        - On Debian/Ubuntu: sudo apt-get install libcpr-dev
        - On Arch Linux: yay -S cpr --mflags "--nocheck"
     - For nlohmann-json:
        - On Debian/Ubuntu: sudo apt-get install nlohmann-json-dev
        - On Arch Linux: yay -S nlohmann-json

    - Alternatively, you can include the single-header versions of these libraries in your project.

    
    COMPILE the program using: g++ top_articles.cpp -o top_articles -lcpr
    RUN the program using: ./top_articles
*/



struct Article{
    std::string name;
    int num_comments;
};
bool compareArticles(const Article& a, const Article& b) {
    if (a.num_comments != b.num_comments) {
        return a.num_comments > b.num_comments; 
    }
    return a.name > b.name; 
}

std::vector<std::string> getArticleNames(const std::vector<Article>& articles) {
    std::vector<std::string> names;
    for (const auto& article : articles) {
        names.push_back(article.name);
    }
    return names;
}

std::vector<std::string> topArticles(int limit) {
    
    std::vector<Article> articles;
    std::string url = "https://jsonmock.hackerrank.com/api/articles";
    // get total number of pages to fetch
    cpr::Response initial_response = cpr::Get(cpr::Url{url});
    if (initial_response.status_code != 200) {
        std::cerr << "Failed to fetch initial data. Status code: " << initial_response.status_code << std::endl;
        return {};  // return empty vector if the request fails
    }
    auto initial_json = nlohmann::json::parse(initial_response.text);
    int total_pages = initial_json["total_pages"].get<int>();

    //fetch articles from all pages
    for(int page = 1; page <= total_pages; page ++){
        cpr::Response r = cpr::Get(cpr::Url{url}, cpr::Parameters{{"page", std::to_string(page)}});

        if (r.status_code == 200) {
            auto json_response = nlohmann::json::parse(r.text);
            for (const auto& article : json_response["data"]) {
                Article art;
                if (article.contains("title") && !article["title"].is_null()) {
                    art.name = article["title"];
                } else if (article.contains("story_title") && !article["story_title"].is_null()) {
                    art.name = article["story_title"];
                }else{
                    continue;
                }
                
                art.num_comments = (article.contains("num_comments") && !article["num_comments"].is_null()) 
                   ? article["num_comments"].get<int>() 
                   : 0;

                articles.push_back(art);
            }
        } else {
            std::cerr << "Failed to fetch articles in page " << page << ". Status code: " << r.status_code << std::endl;
            return {};  // return empty vector if the request fails
        }
    }

    std::sort(articles.begin(), articles.end(), compareArticles);
    //limit the number of articles to return based on the specified limit
    if (articles.size() > limit) {
        articles.resize(limit);
    }
    return getArticleNames(articles);    
}


int main() {
    int limit = 2; 
    std::vector<std::string> articleNames = topArticles(limit);
    for (const auto& name : articleNames) {
        std::cout << name << std::endl;
    }
    return 0;
}