#include <bits/stdc++.h>
using namespace std;

int g[200005];

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        long long k, L;
        int m;
        cin >> k >> L >> m;
        int w = 0;
        long long B = 1;
        while (w < 9)
        {
            long long b = B * 10;
            if (k > (L + 1) / (b * (b - 1)))
                break;
            B = b;
            ++w;
        }
        bool ok = w > 0;
        for (int i = 0; i < m; ++i)
        {
            cin >> g[i];
            if (g[i] >= B)
                ok = false;
        }
        cout << w << ' ';
        if (!ok)
        {
            cout << "INVALID\n";
            continue;
        }
        while (m > 1 && g[m - 1] == 0)
            --m;
        cout << g[m - 1] << setfill('0');
        for (int i = m - 2; i >= 0; --i)
            cout << setw(w) << g[i];
        cout << '\n';
    }
}
