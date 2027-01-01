#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Rule
{
    int k, w;
};
vector<int> v[N];
vector<Rule> a[N];
int n;
long long ans[N], expire[N];
void dfs(int x, int d, long long sum)
{
    sum -= expire[d];
    for (Rule t : a[x])
    {
        sum += t.w;
        expire[min(n, d + t.k + 1)] += t.w;
    }
    ans[x] = sum;
    for (int y : v[x])
        dfs(y, d + 1, sum);
    for (Rule t : a[x])
        expire[min(n, d + t.k + 1)] -= t.w;
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        v[x].push_back(i);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, k, w;
        scanf("%d%d%d", &x, &k, &w);
        a[x].push_back({k, w});
    }
    dfs(1, 0, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", ans[i], i == n ? '\n' : ' ');
}
