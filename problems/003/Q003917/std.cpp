#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, int> dir;
map<tuple<int, int, int>, int> linecnt;
int main()
{
    int n;
    cin >> n;
    long long same = 0, par = 0, per = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        if (a < 0 || (!a && b < 0))
            a = -a, b = -b, c = -c;
        int g = gcd(a, b), h = gcd(g, c);
        auto key = make_tuple(a / h, b / h, c / h);
        int last = linecnt[key];
        same += last;
        int x = a / g, y = b / g;
        par += dir[{x, y}] - last;
        int u = -y, v = x;
        if (u < 0 || (!u && v < 0))
            u = -u, v = -v;
        per += dir[{u, v}];
        ++linecnt[key];
        ++dir[{x, y}];
    }
    cout << same << " " << par << " " << per << " " << 1LL * n * (n - 1) / 2 - same - par - per;
}
