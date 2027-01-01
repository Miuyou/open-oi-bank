#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n, t;
    cin >> n >> t;
    long long v = 1, u = 0;
    while (n--)
    {
        int x;
        scanf("%d", &x);
        long long w = (t - x + mod) % mod;
        u = (u * w + v) % mod;
        v = v * w % mod;
    }
    cout << v << " " << u;
}
