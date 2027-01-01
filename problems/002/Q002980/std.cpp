#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int a[N];
vector<int> b[N];
vector<long long> s[N];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    int g = gcd(n, m);
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    for (int j = 0; j < m; ++j)
    {
        int x;
        scanf("%d", &x);
        b[j % g].push_back(x);
    }
    for (int j = 0; j < g; ++j)
    {
        sort(b[j].begin(), b[j].end());
        s[j].push_back(0);
        for (int x : b[j])
            s[j].push_back(s[j].back() + x);
    }
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int j = i % g;
        long long x = a[i], c = b[j].size();
        int k = lower_bound(b[j].begin(), b[j].end(), x) - b[j].begin();
        ans += k * x - s[j][k] + s[j][c] - s[j][k] - (c - k) * x;
    }
    printf("%lld\n", ans);
}
