#include <bits/stdc++.h>
using namespace std;
const int N = 90;
int n, m;
string a[N];
void slide(char c)
{
    bool row = c == 'L' || c == 'R';
    int len = row ? m : n;
    int d = c == 'L' || c == 'U' ? 1 : -1;
    int start = d == 1 ? 0 : len - 1;
    for (int i = 0; i < (row ? n : m); ++i)
    {
        int p = start;
        for (int j = start; j >= 0 && j < len; j += d)
        {
            char &x = row ? a[i][j] : a[j][i];
            if (x == '#')
                p = j + d;
            else if (x != '.')
            {
                char &y = row ? a[i][p] : a[p][i];
                swap(x, y);
                p += d;
            }
        }
    }
}
int k;
bool mark[N][N];
void scan(bool row)
{
    int len = row ? m : n;
    for (int i = 0; i < (row ? n : m); ++i)
    {
        int l = 0;
        while (l < len)
        {
            int r = l + 1;
            char x = row ? a[i][l] : a[l][i];
            while (r < len && (row ? a[i][r] : a[r][i]) == x)
                ++r;
            if (x != '.' && x != '#' && r - l >= k)
            {
                for (int j = l; j < r; ++j)
                {
                    if (row)
                        mark[i][j] = true;
                    else
                        mark[j][i] = true;
                }
            }
            l = r;
        }
    }
}
bool clearblock()
{
    scan(true);
    scan(false);
    bool ok = false;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (!mark[i][j])
                continue;
            a[i][j] = '.';
            mark[i][j] = false;
            ok = true;
        }
    }
    return ok;
}
int main()
{
    int q;
    cin >> n >> m >> q >> k;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    string s;
    cin >> s;
    for (char c : s)
    {
        do
        {
            slide(c);
        } while (clearblock());
    }
    for (int i = 0; i < n; ++i)
        cout << a[i] << "\n";
}
