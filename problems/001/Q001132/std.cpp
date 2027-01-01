#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N], ans[N];
int main()
{
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> v;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        scanf("%d%d%d", &l, &r, &c[i]);
        v.push_back({l, i});
        v.push_back({r + 1, -i});
    }
    sort(v.begin(), v.end());
    set<int> st;
    for (int i = 0; i < 2 * n; ++i)
    {
        int x = v[i].first, id = v[i].second;
        if (id > 0)
            st.insert(id);
        else
            st.erase(-id);
        if (i + 1 == 2 * n || v[i + 1].first == x || st.empty())
            continue;
        auto it = st.begin();
        int a = *it, b = 0;
        ++it;
        if (it != st.end())
            b = *it;
        if (c[a] != c[b])
            ans[a] += v[i + 1].first - x;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
