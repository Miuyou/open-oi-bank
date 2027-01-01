#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    cin >> n >> q;
    long long l = -1000000000, r = 1000000000, k = 1, b = 0;
    while (n--)
    {
        char t;
        long long a;
        cin >> t;
        if (t == 'R')
        {
            k = -k;
            b = -b;
            swap(l, r);
            l = -l;
            r = -r;
            continue;
        }
        cin >> a;
        if (t == 'A')
        {
            l += a;
            r += a;
            b += a;
        }
        else if (t == 'L')
        {
            l = max(l, a);
            r = max(r, a);
        }
        else
        {
            l = min(l, a);
            r = min(r, a);
        }
    }
    for (int i = 1; i <= q; ++i)
    {
        long long x;
        scanf("%lld", &x);
        printf("%lld%c", clamp(k * x + b, l, r), i == q ? '\n' : ' ');
    }
}
