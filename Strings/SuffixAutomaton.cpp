struct SuffixAutomaton {
    struct State {
        int len = 0;
        int link = -1;
        int firstpos = -1;
        ll occ = 0;
        map<char, int> next;
    };

    vector<State> st;
    vector<int> order;
    int last;

    SuffixAutomaton() {
        init();
    }

    // =====================================================
    // CONSTRUCTION
    // =====================================================

    void init() {
        st.clear();
        st.push_back(State());
        last = 0;
    }

    int newState() {
        st.push_back(State());
        return (int)st.size() - 1;
    }

    void extend(char c) {
        int cur = newState();

        st[cur].len = st[last].len + 1;
        st[cur].firstpos = st[cur].len - 1;
        st[cur].occ = 1;

        int p = last;

        while (p != -1 && !st[p].next.count(c)) {
            st[p].next[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        }
        else {
            int q = st[p].next[c];

            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            }
            else {
                int clone = newState();

                st[clone] = st[q];
                st[clone].len = st[p].len + 1;
                st[clone].occ = 0;

                while (p != -1) {
                    auto it = st[p].next.find(c);

                    if (it == st[p].next.end() || it->second != q)
                        break;

                    it->second = clone;
                    p = st[p].link;
                }

                st[q].link = clone;
                st[cur].link = clone;
            }
        }

        last = cur;
    }

    void build(const string &s) {
        init();

        for (char c : s)
            extend(c);

        buildOrder();
    }

    // =====================================================
    // AUXILIARY
    // =====================================================

    void buildOrder() {
        int n = st.size();

        order.resize(n);
        iota(order.begin(), order.end(), 0);

        sort(order.begin(), order.end(), [&](int a, int b) {
            return st[a].len < st[b].len;
        });
    }

    // =====================================================
    // BASIC QUERIES
    // =====================================================

    // Check whether a string is a substring of S.
    bool contains(const string &s) const {
        int v = 0;

        for (char c : s) {
            auto it = st[v].next.find(c);

            if (it == st[v].next.end())
                return false;

            v = it->second;
        }

        return true;
    }

    // Number of distinct non-empty substrings of S.
    ll distinctSubstrings() const {
        ll ans = 0;

        for (int v = 1; v < (int)st.size(); v++) {
            ans += st[v].len - st[st[v].link].len;
        }

        return ans;
    }

    // =====================================================
    // OPTIONAL METHODS - COPY WHEN NEEDED
    // =====================================================

    /*
    // Propagate occurrence counts through suffix links.
    // Call only once after construction.

    void buildOccurrences() {
        for (int i = (int)order.size() - 1; i > 0; i--) {
            int v = order[i];
            st[st[v].link].occ += st[v].occ;
        }
    }


    // Number of occurrences of a pattern.
    // Requires buildOccurrences() beforehand.

    ll countOccurrences(const string &s) const {
        int v = 0;

        for (char c : s) {
            auto it = st[v].next.find(c);

            if (it == st[v].next.end())
                return 0;

            v = it->second;
        }

        return st[v].occ;
    }


    // First occurrence of a pattern (0-indexed).
    // Returns -1 if it does not exist.

    int firstOccurrence(const string &s) const {
        int v = 0;

        for (char c : s) {
            auto it = st[v].next.find(c);

            if (it == st[v].next.end())
                return -1;

            v = it->second;
        }

        return st[v].firstpos - (int)s.size() + 1;
    }


    // Longest common substring between S and another string.

    int longestCommonSubstring(const string &s) const {
        int v = 0, l = 0, ans = 0;

        for (char c : s) {
            while (v != 0 && !st[v].next.count(c)) {
                v = st[v].link;
                l = st[v].len;
            }

            if (st[v].next.count(c)) {
                v = st[v].next.at(c);
                l++;
            }
            else {
                v = 0;
                l = 0;
            }

            ans = max(ans, l);
        }

        return ans;
    }


    // K-th lexicographically smallest distinct substring.
    // k is 1-indexed. Returns "" if k is invalid.

    string kthSubstring(ll k) const {
        if (k <= 0) return "";

        int n = st.size();
        vector<ll> dp(n, 0);

        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];

            for (auto [c, u] : st[v].next) {
                dp[v] += 1 + dp[u];
                dp[v] = min(dp[v], k);
            }
        }

        if (dp[0] < k) return "";

        string ans;
        int v = 0;

        while (k > 0) {
            bool found = false;

            for (auto [c, u] : st[v].next) {
                ll cnt = 1 + dp[u];

                if (k > cnt) {
                    k -= cnt;
                }
                else {
                    ans += c;
                    k--;

                    if (k == 0) return ans;

                    v = u;
                    found = true;
                    break;
                }
            }

            if (!found) return "";
        }

        return ans;
    }
    */
};
