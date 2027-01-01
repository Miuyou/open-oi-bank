#include <bits/stdc++.h>
using namespace std;
long long n, k;
long long sum(long long x)
{
    long long d = max(0LL, x - (n - k));
    return x * k - d * (d + 1) / 2;
}
int main()
{
    int q;
    cin >> n >> k >> q;
    cout << sum(n) << "\n";
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            long long i, j;
            cin >> i >> j;
            if (i >= j || j - i > k)
                cout << "-1\n";
            else
                cout << sum(i - 1) + j - i - 1 << "\n";
        }
        else
        {
            long long p;
            cin >> p;
            if (p >= sum(n))
            {
                cout << "-1 -1\n";
                continue;
            }
            long long l = 1, r = n;
            while (l < r)
            {
                long long mid = (l + r) / 2;
                if (sum(mid) > p)
                    r = mid;
                else
                    l = mid + 1;
            }
            cout << l << " " << l + 1 + p - sum(l - 1) << "\n";
        }
    }
}
