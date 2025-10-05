#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <sstream>
#include <string_view>
#include <vector>

using namespace std;

class Domain {
public:
    explicit Domain(string value) : value_("." + std::move(value)) {
        reverse(value_.begin(), value_.end());
    };  // dot for proper compare

    bool operator == (const Domain& other) const {
        return value_ == other.value_;
    }
    bool operator < (const Domain& other) const {
        return value_ < other.value_;
    }

    // true, если this поддомен other
    bool IsSubdomain(const Domain& other) const {
        if (value_.size() < other.value_.size()) {
            return false;
        }
        // check if this domain starts with the other domain (prefix matching)
        return value_.compare(0, other.value_.size(), other.value_) == 0;
    }
    const string& GetValue() const {
        return value_;
    }

private:
    string value_;
};

class DomainChecker {
public:
    template <typename RandomIt>
    explicit DomainChecker(RandomIt start, RandomIt end) {
        vector<Domain> sorted_domains(start, end);
        sort(sorted_domains.begin(), sorted_domains.end());

        // remove subdomains and store in vector for binary search
        for (const auto& domain : sorted_domains) {
            if (forbidden_.empty() || !domain.IsSubdomain(forbidden_.back())) {
                forbidden_.push_back(domain);
            }
        }
    };

    // true, если домен запрещён
    bool IsForbidden(const Domain& other) {
        auto it = upper_bound(forbidden_.begin(), forbidden_.end(), other);

        if (it != forbidden_.begin() && other.IsSubdomain(*(--it))) {
            return true;
        }
        return false;
    }

private:
    std::vector<Domain> forbidden_;
};


template<typename Number>
const std::vector<Domain> ReadDomains(istream& in , Number num) {
    std::vector<Domain> result;
    result.reserve(num);
    string line;
    for (Number i=1; i <= num; ++i) {
        getline(in, line);
        result.emplace_back(std::move(line));
    }
    return result;
}

template <typename Number>
Number ReadNumberOnLine(istream& input) {
    string line;
    getline(input, line);

    Number num;
    std::istringstream(line) >> num;

    return num;
}

int main() {
    const std::vector<Domain> forbidden_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    DomainChecker checker(forbidden_domains.begin(), forbidden_domains.end());

    const std::vector<Domain> test_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    for (const Domain& domain : test_domains) {
        cout << (checker.IsForbidden(domain) ? "Bad"sv : "Good"sv) << endl;
    }
}
