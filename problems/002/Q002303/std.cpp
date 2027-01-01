#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long long p = 0, q = 0, ans = 0;
    while (n--)
    {
        int x, t;
        cin >> x >> t;
        if (x == 0)
            p = q = 0;
        else
        {
            p += t;
            if (q)
                q += t;
            if (x < 0)
                swap(p, q);
        }
        ans = max(ans, p);
    }
    cout << ans;
}
