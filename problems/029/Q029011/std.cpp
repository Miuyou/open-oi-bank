#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N];
int main()
{
    int n, h;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    int x = h, y = h, t = 0;
    while (y && p[y])
    {
        y = p[y];
        ++t;
        if (!p[y])
            break;
        y = p[y];
        ++t;
        x = p[x];
        if (x == y)
        {
            cout << "MATCH " << t << " " << x << "\n";
            return 0;
        }
    }
    cout << "END " << t << " " << x << "\n";
}
