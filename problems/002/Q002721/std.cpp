#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int f[18][N], a[N];
int jump(int x, int k)
{
    for (int j = 0; k; ++j, k >>= 1)
        if (k & 1)
            x = f[j][x];
    return x;
}
void dfs(int x)
{
    for (auto y : v[x])
    {
        dfs(y);
        a[x] += a[y];
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        cin >> f[0][i];
        v[f[0][i]].push_back(i);
    }
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        a[jump(i, l)]++;
        a[jump(i, r + 1)]--;
    }
    dfs(1);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
