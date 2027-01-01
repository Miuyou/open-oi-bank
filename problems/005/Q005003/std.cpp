#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, q, p = 0;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    while (q--)
    {
        int t;
        long long x;
        cin >> t >> x;
        if (t == 1)
            p = (p + n - x % n) % n;
        else
        {
            int i = (p + x - 1) % n;
            if (t == 2)
                cout << a[i] << "\n";
            else
                cin >> a[i];
        }
    }
}
