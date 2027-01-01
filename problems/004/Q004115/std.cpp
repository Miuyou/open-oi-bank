#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, mod = 1000000007;
vector<int> v[N];
long long a[N], b[N], c[N];
void dfs(int x, int fa)
{
    a[x] = c[x] = 1;
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        a[x] = a[x] * c[y] % mod;
        b[x] = (b[x] * b[y] + c[x] * a[y]) % mod;
        c[x] = c[x] * b[y] % mod;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << (a[1] + b[1]) % mod;
}
