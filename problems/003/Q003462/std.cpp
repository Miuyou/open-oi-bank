#include <bits/stdc++.h>
using namespace std;
double f[10005], g[10005];
int calc(int n, double a[])
{
    int sum = 0;
    a[0] = 1;
    while (n--)
    {
        int v, p;
        cin >> v >> p;
        double r = p / 100.0;
        sum += v;
        for (int x = sum; x >= 0; --x)
        {
            a[x] *= 1 - r;
            if (x >= v)
                a[x] += a[x - v] * r;
        }
    }
    return sum;
}
int main()
{
    int n, m;
    cin >> n >> m;
    int l = calc(n, f), r = calc(m, g);
    double win = 0, tie = 0, pre = 0;
    for (int i = 0; i <= max(l, r); ++i)
    {
        win += f[i] * pre;
        tie += f[i] * g[i];
        pre += g[i];
    }
    printf("%.12f %.12f\n", win, tie);
}
