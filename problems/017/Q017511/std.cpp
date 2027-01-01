#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], s[N][3];
vector<int> e[N];
long long f[8];
void merge(int b[])
{
    for (int mask = 6; mask >= 0; --mask)
    {
        for (int c = 0; c < 3; ++c)
            if (!(mask >> c & 1))
                f[mask | (1 << c)] += f[mask] * b[c];
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        s[i][c - 1] = 1;
    }
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        e[p[i]].push_back(i);
    }
    for (int i = n; i > 1; --i)
        for (int c = 0; c < 3; ++c)
            s[p[i]][c] += s[i][c];
    long long ans = 0;
    for (int u = 1; u <= n; ++u)
    {
        fill(f, f + 8, 0);
        f[0] = 1;
        int b[3];
        for (int c = 0; c < 3; ++c)
            b[c] = s[1][c] - s[u][c];
        merge(b);
        for (int v : e[u])
            merge(s[v]);
        ans += f[7];
    }
    cout << ans;
}
