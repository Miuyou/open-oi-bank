#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
long long power(long long a, int k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        k >>= 1;
    }
    return ans;
}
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
        int k;
        scanf("%d", &k);
        vector<int> a(k), ord;
        for (int &x : a)
            scanf("%d", &x);
        sort(a.begin(), a.end(), cmp);
        for (int x : a)
            ord.push_back(dfn[x]);
        long long fac = 1, den = 1;
        for (int i = 0; i < k; ++i)
        {
            int j = upper_bound(ord.begin(), ord.end(), r[a[i]]) - ord.begin();
            den = den * (j - i) % mod;
            fac = fac * (i + 1) % mod;
        }
        printf("%lld\n", fac * power(den, mod - 2) % mod);
    }
}
