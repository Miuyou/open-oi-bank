#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
long long f[N];
int c[10];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= 9; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
    {
        f[i] = 1e18;
        for (int x = i; x; x /= 10)
        {
            int d = x % 10;
            if (d)
                f[i] = min(f[i], f[i - d] + c[d]);
        }
    }
    cout << f[n];
}
