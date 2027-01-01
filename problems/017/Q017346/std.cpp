#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
const long long inf = 1LL << 60;
struct Node
{
    long long val;
    int cnt;
    void add(long long x, int y)
    {
        if (x < val)
        {
            val = x;
            cnt = y;
        }
        else if (x == val)
            cnt = (cnt + y) % mod;
    }
} f[2][25][25];
int main()
{
    string s, p, q;
    cin >> s >> p >> q;
    int u = p.size(), v = q.size();
    for (int i = 0; i < u; ++i)
    {
        for (int j = 0; j < v; ++j)
            f[0][i][j] = {inf, 0};
    }
    f[0][0][0] = {0, 1};
    int a = 0;
    for (char c : s)
    {
        int w, b = a ^ 1;
        cin >> w;
        for (int i = 0; i < u; ++i)
        {
            for (int j = 0; j < v; ++j)
                f[b][i][j] = {inf, 0};
        }
        for (int i = 0; i < u; ++i)
        {
            for (int j = 0; j < v; ++j)
            {
                auto [val, cnt] = f[a][i][j];
                if (val == inf)
                    continue;
                f[b][i][j].add(val + w, cnt);
                int x = i + (p[i] == c), y = j + (q[j] == c);
                if (x < u && y < v)
                    f[b][x][y].add(val, cnt);
            }
        }
        a = b;
    }
    Node ans = {inf, 0};
    for (int i = 0; i < u; ++i)
    {
        for (int j = 0; j < v; ++j)
            ans.add(f[a][i][j].val, f[a][i][j].cnt);
    }
    cout << ans.val << " " << ans.cnt;
}
