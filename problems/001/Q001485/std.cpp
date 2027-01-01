#include <bits/stdc++.h>
using namespace std;
int s[520][520];
string a[520];
int freecells(int r, int c, int n)
{
    if (n == 1)
        return a[r][c] == '.';
    int u = r + n - 1, v = c + n - 1;
    int cnt = s[u + 1][v + 1] - s[r][v + 1] - s[u + 1][c] + s[r][c];
    for (int i : {r, u})
    {
        for (int j : {c, v})
        {
            if (a[i][j] == 'X')
                --cnt;
        }
    }
    return cnt;
}
bool solve(int r, int c, int n)
{
    if (n == 1)
        return a[r][c] != '.';
    int h = n / 2, cnt = 0;
    for (int i = 0; i < 4; ++i)
    {
        int u = r + i / 2 * h, v = c + i % 2 * h;
        int t = freecells(u, v, h) % 3;
        if (t == 2)
            return false;
        if (t == 1)
        {
            int x = r + h - 1 + i / 2, y = c + h - 1 + i % 2;
            if (a[x][y] != '.')
                return false;
            a[x][y] = 'X';
            ++cnt;
        }
    }
    if (cnt != 0 && cnt != 3)
        return false;
    for (int i = 0; i < 4; ++i)
    {
        if (!solve(r + i / 2 * h, c + i % 2 * h, h))
            return false;
    }
    return true;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < n; ++j)
            s[i + 1][j + 1] = s[i + 1][j] + s[i][j + 1] - s[i][j] + (a[i][j] == '.');
    }
    cout << (solve(0, 0, n) ? "Yes" : "No");
}
