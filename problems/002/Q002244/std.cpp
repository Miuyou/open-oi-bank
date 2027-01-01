#include <bits/stdc++.h>
using namespace std;
int c[5010];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    if (k > n)
    {
        cout << "0 0";
        return 0;
    }
    c[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
        for (int j = min(i, k); j >= 1; --j)
            c[j] = (c[j] + c[j - 1]) % m;
    long long t = c[k];
    for (int i = 1; i <= k; ++i)
        t = t * i % m;
    cout << c[k] << " " << t;
}
