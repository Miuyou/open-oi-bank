#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
pair<int, int> e[N];
int main()
{
    int n, m, b;
    cin >> n >> m >> b;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        e[2 * i - 1] = {l, 1};
        e[2 * i] = {r + 1, -1};
    }
    sort(e + 1, e + 2 * n + 1);
    int s = 1;
    for (int i = 1; i <= 2 * n;)
    {
        int x = e[i].first, d = 0;
        while (i <= 2 * n && e[i].first == x)
            d += e[i++].second;
        if (x >= 2 && x <= m && d)
            ++s;
    }
    int h = 0;
    long long size = 1;
    while (size < s)
    {
        size *= b;
        ++h;
    }
    cout << h;
}
