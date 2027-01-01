#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int rt, l[N], r[N];

int f[N];
void dfs(int x, int k)
{
    if (!x)
        return;
    k ^= f[x];
    dfs(k ? r[x] : l[x], k);
    printf("%d ", x);
    dfs(k ? l[x] : r[x], k);
}
int main()
{
    int q;
    cin >> n >> rt >> q;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    while (q--)
    {
        int x;
        cin >> x;
        f[x] ^= 1;
    }
    dfs(rt, 0);
}
