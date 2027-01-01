#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int rad[2 * N], nxt[7][N];
int first(int l, int r, int p, int k)
{
    int a = 0, b = k + 1;
    while (a < b)
    {
        int m = (a + b) / 2;
        if (nxt[p][l + m] + p > r - m)
            b = m;
        else
            a = m + 1;
    }
    return a;
}
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    s = " " + s;
    string t(2 * n + 2, '#');
    for (int i = 1; i <= n; ++i)
        t[2 * i] = s[i];
    for (int i = 1, c = 0, b = 0; i <= 2 * n + 1; ++i)
    {
        int h = i <= b ? min(rad[2 * c - i], b - i) : 0;
        while (i - h > 1 && i + h < 2 * n + 1 && t[i - h - 1] == t[i + h + 1])
            ++h;
        rad[i] = h;
        if (i + h > b)
        {
            c = i;
            b = i + h;
        }
    }
    for (int p = 1; p <= 6; ++p)
    {
        nxt[p][n + 1] = n + 1;
        for (int i = n; i; --i)
        {
            if (i + p <= n && s[i] != s[i + p])
                nxt[p][i] = i;
            else
                nxt[p][i] = nxt[p][i + 1];
        }
    }
    while (q--)
    {
        int l, r, d;
        cin >> l >> r >> d;
        if (rad[l + r] < r - l || r - l + 1 < d)
        {
            cout << "0\n";
            continue;
        }
        int k = (r - l + 1 - d) / 2, h = k + 1;
        for (int p = 1; p < d; ++p)
            h = min(h, first(l, r, p, k));
        cout << max(0, h - first(l, r, d, k)) << "\n";
    }
}
