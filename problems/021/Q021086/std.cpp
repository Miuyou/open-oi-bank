#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = 400010;
int root[N], tr[M][2], cnt[M], tot;
int insert(int x, const string &s, int i)
{
    int u = ++tot;
    cnt[u] = cnt[x] + 1;
    tr[u][0] = tr[x][0];
    tr[u][1] = tr[x][1];
    if (i < (int)s.size())
    {
        int b = s[i] - '0';
        tr[u][b] = insert(tr[x][b], s, i + 1);
    }
    return u;
}
int count_node(int x, int y, int z)
{
    return cnt[x] + cnt[y] - 2 * cnt[z];
}
void query(int x, int y, int z, int k)
{
    if (count_node(x, y, z) < k)
    {
        cout << "-1\n";
        return;
    }
    int ans = -1;
    string s;
    while (1)
    {
        int n = count_node(x, y, z);
        int a = count_node(tr[x][0], tr[y][0], tr[z][0]);
        int b = count_node(tr[x][1], tr[y][1], tr[z][1]);
        if (n == 1 && !s.empty() && ans < 0)
            ans = s.size();
        if (k <= n - a - b)
            break;
        k -= n - a - b;
        int v = k > a;
        if (v)
            k -= a;
        x = tr[x][v];
        y = tr[y][v];
        z = tr[z][v];
        s += '0' + v;
    }
    cout << s << " " << ans << "\n";
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        string s;
        cin >> p >> s;
        root[i] = insert(root[p], s, 0);
    }
    while (q--)
    {
        int a, b, c, k;
        cin >> a >> b >> c >> k;
        query(root[a], root[b], root[c], k);
    }
}
