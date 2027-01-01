#include <bits/stdc++.h>
using namespace std;
const int N = 100 + 2;
const int M = 1000 + 2;
char s[M][N];
bool holds(bool p, bool q, int k)
{
    if (k == 1 || k == 5)
        return !p || q;
    if (k == 2)
        return p && !q;
    if (k == 3)
        return !p || !q;
    return !q || p;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        cin >> (s[i] + 1);
    while (q--)
    {
        int u, v, k;
        cin >> u >> v >> k;
        int ans = 0;
        for (int i = 1; i <= m; ++i)
            if (holds(s[i][u] == '1', s[i][v] == '1', k))
                ++ans;
        cout << ans << "\n";
    }
}
