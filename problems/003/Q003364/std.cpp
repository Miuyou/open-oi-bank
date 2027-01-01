#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
const long long inf = 1LL << 60;
int m;
long long f[2][N];
int read()
{
    char s[20];
    cin >> s;
    int a = 0;
    for (int i = 0; i < m; ++i)
        if (s[i] == '1')
            a |= 1 << i;
    return a;
}
int main()
{
    int n;
    cin >> n >> m;
    int s = read(), t = read();
    fill(f[0], f[0] + (1 << m), inf);
    f[0][s] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c, p = i & 1, q = p ^ 1;
        cin >> c;
        int a = read();
        for (int x = 0; x < (1 << m); ++x)
            f[p][x] = min(f[q][x], f[q][x ^ a] + c);
    }
    if (f[n & 1][t] == inf)
        cout << -1;
    else
        cout << f[n & 1][t];
}
