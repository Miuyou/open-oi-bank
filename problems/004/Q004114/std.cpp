#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
int x[M], y[M];
char s[N];
bool ok[N];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    for (int i = 1; i <= n; ++i)
        ok[i] = s[i] == '1';
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        if (s[x[i]] == '0')
            ok[y[i]] = false;
        if (s[y[i]] == '0')
            ok[x[i]] = false;
    }
    long long k = count(ok + 1, ok + n + 1, true);
    long long ans = k * (k - 1) / 2;
    for (int i = 1; i <= m; ++i)
    {
        if (ok[x[i]] && ok[y[i]])
            --ans;
    }
    cout << ans;
}
