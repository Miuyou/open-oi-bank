#include <bits/stdc++.h>
using namespace std;

long long getpos(long long l, long long r)
{
    if (!r)
    {
        if (!l)
            return 1;
        return 2 * l;
    }
    return l + (r - l) / 2;
}

int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int x, m;
        cin >> x >> m;
        long long l = 0, r = 0;
        bool ok = false;
        for (int i = 1; i <= m; ++i)
        {
            long long p = getpos(l, r);
            int v;
            cin >> v;
            cout << p << " ";
            if (v == -1 || v >= x)
            {
                r = p;
                ok = v != -1;
            }
            else
                l = p;
        }
        if (r == l + 1)
            cout << "DONE " << (ok ? r : 0) << "\n";
        else
            cout << "NEXT " << getpos(l, r) << "\n";
    }
}
