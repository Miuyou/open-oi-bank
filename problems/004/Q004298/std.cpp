#include <bits/stdc++.h>
using namespace std;
using I = __int128;
I divisor(I a, I b)
{
    while (b)
    {
        a %= b;
        swap(a, b);
    }
    return a < 0 ? -a : a;
}
struct Q
{
    I x, y;
    Q(I p = 0, I q = 1)
    {
        I g = divisor(p, q);
        if (q < 0)
            g = -g;
        x = p / g;
        y = q / g;
    }
    Q operator-(Q b) const { return Q(x * b.y - b.x * y, y * b.y); }
    Q operator*(Q b) const { return Q(x * b.x, y * b.y); }
    Q operator/(Q b) const { return Q(x * b.y, y * b.x); }
    bool operator<(Q b) const { return x * b.y < b.x * y; }
    bool operator==(Q b) const { return x == b.x && y == b.y; }
};
void print(Q v)
{
    cout << (long long)v.x << " " << (long long)v.y << "\n";
}
int m, n, w, base[10];
Q a[10][25];
void pivot(int i, int j)
{
    Q d = a[i][j];
    for (int k = 0; k <= w; ++k)
        a[i][k] = a[i][k] / d;
    for (int t = 0; t <= m; ++t)
    {
        if (t == i || !a[t][j].x)
            continue;
        Q v = a[t][j];
        for (int k = 0; k <= w; ++k)
            a[t][k] = a[t][k] - v * a[i][k];
    }
    base[i] = j;
}
int steps;
bool optimize()
{
    while (true)
    {
        int j = 1;
        while (j <= w && a[0][j].x >= 0)
            ++j;
        if (j > w)
            return true;
        int h = 0;
        Q best;
        for (int i = 1; i <= m; ++i)
        {
            if (a[i][j].x <= 0)
                continue;
            Q t = a[i][0] / a[i][j];
            if (!h || t < best || (t == best && base[i] < base[h]))
                h = i, best = t;
        }
        if (!h)
            return false;
        pivot(h, j);
        ++steps;
    }
}
int main()
{
    cin >> m >> n;
    w = m + n;
    for (int j = 1; j <= n; ++j)
    {
        int v;
        cin >> v;
        a[0][j] = -v;
    }
    for (int i = 1; i <= m; ++i)
    {
        int v;
        for (int j = 1; j <= n; ++j)
        {
            cin >> v;
            a[i][j] = v;
        }
        cin >> v;
        a[i][0] = v;
        base[i] = n + i;
        a[i][n + i] = 1;
    }
    bool ok = optimize();
    cout << steps << "\n";
    if (!ok)
        cout << "INF\n";
    else
    {
        print(a[0][0]);
        for (int i = 1; i <= m; ++i)
            cout << base[i] << (i == m ? '\n' : ' ');
    }
}
