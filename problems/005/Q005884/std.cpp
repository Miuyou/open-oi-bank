#include <bits/stdc++.h>
using namespace std;
bool f[1000010];
int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> a, b;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        b.clear();
        if (x <= k)
        {
            b.push_back(x);
            for (int v : a)
            {
                long long u = 1LL * v / gcd(v, x) * x;
                if (u > k)
                    break;
                if (u != b.back())
                    b.push_back(u);
            }
        }
        a.swap(b);
        for (int v : a)
            f[v] = 1;
    }
    for (int i = 1; i <= k; ++i)
        if (!f[i])
        {
            cout << i;
            return 0;
        }
    cout << 0;
}
