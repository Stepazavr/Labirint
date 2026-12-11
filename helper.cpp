#include "helper.h"


std::string intVectorToString(const std::vector<int>& values) {
    std::string result;
    for (int value : values) {
        result += std::to_string(value) + " ";
    }
    return result;
}


// Permutations
void recOrdered(int n, std::vector<bool>& used, std::vector<int>& cur,
                std::vector<std::vector<int>>& out) {
    out.push_back(cur);

    for (int x = 0; x < n; ++x) {
        if (used[x]) continue;
        used[x] = true;
        cur.push_back(x);
        recOrdered(n, used, cur, out);
        cur.pop_back();
        used[x] = false;
    }
}

std::vector<std::vector<int>> allOrderedSubsets(int n) {
    std::vector<std::vector<int>> out;
    std::vector<int> cur;
    std::vector<bool> used(n, false);
    recOrdered(n, used, cur, out);
    std::stable_sort(out.begin(), out.end(), [](const std::vector<int>& first, const std::vector<int>& second) {
        return first.size() < second.size();
    });
    return out;
}
