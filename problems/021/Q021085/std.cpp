#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 700010;
int root[N], tr[M][2], tot;
int copy_node(int x)
{
    int u = ++tot;
    tr[u][0] = tr[x][0];
    tr[u][1] = tr[x][1];
    return u;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p, ans = -1;
        string s;
        cin >> p >> s;
        int x = root[p], y = root[i] = copy_node(x);
        for (int j = 0; j < (int)s.size(); ++j)
        {
            int b = s[j] - '0';
            x = tr[x][b];
            if (!x && ans < 0)
                ans = j + 1;
            tr[y][b] = copy_node(x);
            y = tr[y][b];
        }
        cout << ans << "\n";
    }
}
