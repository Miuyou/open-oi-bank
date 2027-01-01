#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
bool win[N], lose[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        win[x] = lose[y] = true;
    }
    int a = 0, b = 0, c = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!lose[i])
            ++a;
        if (!win[i])
            ++b;
        if (!win[i] && !lose[i])
            ++c;
    }
    cout << a + b - 2 - c / 2 << '\n';
}
