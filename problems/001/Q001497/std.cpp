#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    cin >> n >> q;
    string a(n, '?');
    bool ok = true;
    while (q--)
    {
        long long p;
        char c;
        cin >> p >> c;
        for (int i = n; i >= 1; --i)
        {
            long long mid = 1LL << (i - 1);
            if (p == mid)
            {
                if (a[i - 1] != '?' && a[i - 1] != c)
                    ok = false;
                a[i - 1] = c;
                break;
            }
            if (p > mid)
            {
                p = 2 * mid - p;
                c = c == 'U' ? 'D' : 'U';
            }
        }
    }
    if (!ok)
    {
        cout << "0\n";
        return 0;
    }
    long long ways = 1;
    for (char &c : a)
    {
        if (c != '?')
            continue;
        ways *= 2;
        c = 'D';
    }
    cout << ways << "\n"
         << a << "\n";
}
