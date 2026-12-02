class DSU {
public:
    vector<int> parent;
    vector<int> size;
    int n, cnt;

public:
    DSU(int _n) : n(_n), cnt(_n), parent(_n), size(_n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int Leader(int x) {
        return parent[x] == x ? x : parent[x] = Leader(parent[x]);
    }

    bool merge(int x, int y) {
        x = Leader(x);
        y = Leader(y);
        if (x == y) {
            return false;
        }
        if (size[x] < size[y]) {
            swap(x, y);
        }
        parent[y] = x;
        size[x] += size[y];
        --cnt;
        return true;
    }

    bool connected(int x, int y) {
        x = Leader(x);
        y = Leader(y);
        return x == y;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);

        for(auto& x : pairs){
            dsu.merge(x[0], x[1]);
        }

        vector<int> leader(n);
        vector<string> ans(n);
        for(int i = 0; i < n; i++){
            leader[i] = dsu.Leader(i);
            ans[leader[i]] += s[i];
        }

        for(auto& st : ans){
            sort(st.rbegin(), st.rend());
        }

        for(int i = 0; i < n; i++){
            s[i] = ans[leader[i]].back();
            ans[leader[i]].pop_back();
        }

        return s;
    }
};