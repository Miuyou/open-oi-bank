#include <bits/stdc++.h>
using namespace std;
int pos[200005];
int main()
{
    int m, n, q;
    cin >> m >> n >> q;
    while (q--)
    {
        int p, s, t;
        cin >> p >> s >> t;
        pos[s] = p;
        if (!pos[t])
            cout << m - 1 << '\n';
        else if (pos[t] == p)
            cout << 0 << '\n';
        else
            cout << 1 << '\n';
    }
}
