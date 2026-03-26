#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

class EbookManager {
public:
    static constexpr int MAX_USER_ID = 100'000;
    static constexpr int MAX_PAGE_COUNT = 1'000;

    EbookManager() 
        : user_page_(MAX_USER_ID + 1, 0)
        , users_read_at_least_page_(MAX_PAGE_COUNT + 1, 0)
        , active_users_count_(0) 
    {}

    void Read(int user_id, int page) {
        int old_page = user_page_[user_id];

        if (old_page == 0) {
            ++active_users_count_;
        }

        user_page_[user_id] = page;

        for (int p = old_page + 1; p <= page; ++p) {
            ++users_read_at_least_page_[p];
        }
    }

    [[nodiscard]] double Cheer(int user_id) const {
        int current_page = user_page_[user_id];

        if (current_page == 0) {
            return 0.0;
        }

        if (active_users_count_ == 1) {
            return 1.0;
        }

        int users_less_than_current = active_users_count_ - users_read_at_least_page_[current_page];

        return static_cast<double>(users_less_than_current) / (active_users_count_ - 1);
    }

private:
    std::vector<int> user_page_;
    std::vector<int> users_read_at_least_page_;
    int active_users_count_;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    EbookManager manager;

    int query_count;
    if (!(std::cin >> query_count)) {
        return 0;
    }

    for (int i = 0; i < query_count; ++i) {
        std::string command;
        std::cin >> command;

        if (command == "READ") {
            int user_id, page;
            std::cin >> user_id >> page;
            manager.Read(user_id, page);
        } 
        else if (command == "CHEER") {
            int user_id;
            std::cin >> user_id;
            std::cout << std::setprecision(6) << manager.Cheer(user_id) << "\n";
        }
    }

    return 0;
}
