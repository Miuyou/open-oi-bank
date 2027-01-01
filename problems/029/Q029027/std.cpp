#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N];
int main()
{
    int n, h, q;
    cin >> n >> h >> q;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    int b = 0, k = 0;
    while (q--)
    {
        int t, x;
        cin >> t >> x;
        while (h && k < t)
        {
            int y = p[h];
            p[h] = b;
            b = h;
            h = y;
            ++k;
        }
        cout << h << " " << b << " " << p[x] << "\n";
    }
}
