#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int m, l[N], r[N], sz[N], c[N][N];
long long dfs(int x)
{
    if (!x)
        return 1;
    long long a = dfs(l[x]), b = dfs(r[x]);
    sz[x] = 1 + sz[l[x]] + sz[r[x]];
    return a * b % m * c[sz[x] - 1][sz[l[x]]] % m;
}

int main()
{
    int n;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 0; i <= n; ++i)
    {
        c[i][0] = 1 % m;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % m;
    }
    cout << dfs(1);
}
