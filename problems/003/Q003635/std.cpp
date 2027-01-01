#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
vector<int> v[N];
int dfn[N], r[N], tim;
void dfs(int x)
{
    dfn[x] = ++tim;
    for (int y : v[x])
        dfs(y);
    r[x] = tim;
}
bool cmp(int x, int y)
{
    return dfn[x] < dfn[y];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        v[p].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int k, c;
        scanf("%d%d", &k, &c);
        vector<int> a(k), st;
        for (int &x : a)
            scanf("%d", &x);
        sort(a.begin(), a.end(), cmp);
        long long ans = 1;
        for (int x : a)
        {
            while (!st.empty() && r[st.back()] < dfn[x])
                st.pop_back();
            ans = ans * max(0, c - (int)st.size()) % mod;
            st.push_back(x);
        }
        printf("%lld\n", ans);
    }
}
