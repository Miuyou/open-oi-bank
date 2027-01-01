#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        long long s, l, r, u, v, a, b, m;
        cin >> s >> l >> r >> u >> v >> a >> b >> m;
        if (l * u > s || r * v < s)
        {
            cout << "NONE\n";
            continue;
        }
        long long L = a * l, R = a * r, U = b * u, V = b * v;
        long long k = a * b * s, t;
        if (L * L > k || V * V < k)
        {
            cout << "H ";
            t = L * V >= k ? L : V;
        }
        else if (U * U > k || R * R < k)
        {
            cout << "V ";
            t = U * R >= k ? U : R;
        }
        else
        {
            cout << "EQUAL " << (m * m >= 4 * k ? "YES" : "NO") << '\n';
            continue;
        }
        cout << (m * t >= t * t + k ? "YES" : "NO") << '\n';
    }
}
