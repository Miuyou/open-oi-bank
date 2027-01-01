#include <bits/stdc++.h>
using namespace std;
const int M = 1000000007;
int f[1000010];
int main()
{
    int n;
    cin >> n;
    f[0] = f[1] = 1;
    f[2] = 3;
    for (int i = 3; i <= n; ++i)
        f[i] = (f[i - 1] + 2LL * f[i - 3]) % M;
    cout << f[n];
}
