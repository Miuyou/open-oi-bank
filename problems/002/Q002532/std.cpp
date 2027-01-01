#include <bits/stdc++.h>
using namespace std;
int a[6][6], row[6], col[6], box[6], ans;
int id(int x, int y)
{
    return x / 2 * 2 + y / 3;
}
int used(int x, int y)
{
    return row[x] | col[y] | box[id(x, y)];
}
void flip(int x, int y, int bit)
{
    row[x] ^= bit;
    col[y] ^= bit;
    box[id(x, y)] ^= bit;
    a[x][y] ^= bit;
}
void dfs()
{
    int x = -1, y = -1, m = 7;
    for (int i = 0; i < 6; ++i)
        for (int j = 0; j < 6; ++j)
        {
            if (a[i][j])
                continue;
            int t = 6 - __builtin_popcount(used(i, j));
            if (!t)
                return;
            if (t < m)
                m = t, x = i, y = j;
        }
    if (x == -1)
    {
        ans++;
        return;
    }
    int s = 63 ^ used(x, y);
    while (s && ans < 2)
    {
        int b = s & -s;
        s -= b;
        flip(x, y, b);
        dfs();
        flip(x, y, b);
    }
}
int main()
{
    for (int i = 0; i < 6; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < 6; ++j)
        {
            if (s[j] == '0')
                continue;
            int b = 1 << (s[j] - '1');
            if (used(i, j) & b)
            {
                cout << "NONE";
                return 0;
            }
            flip(i, j, b);
        }
    }
    dfs();
    if (!ans)
        cout << "NONE";
    else
        cout << (ans == 1 ? "ONE" : "MANY");
}
