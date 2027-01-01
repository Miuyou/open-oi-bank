#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, p = 0;
    int q;
    cin >> n >> q;
    bool fail = false;
    while (q--)
    {
        char c;
        cin >> c;
        if (c == 'C')
        {
            fail = false;
            continue;
        }
        long long x;
        cin >> x;
        if (c == 'S')
        {
            if (!fail)
                p = x;
        }
        else
        {
            long long k = fail ? 0 : min(x, n - p);
            p += k;
            if (k < x)
                fail = true;
            cout << k << ' ' << fail << '\n';
        }
    }
}
