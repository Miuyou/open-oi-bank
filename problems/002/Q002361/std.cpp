#include <bits/stdc++.h>
using namespace std;
const int N = 5005;
long long f[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int p, v;
        cin >> p >> v;
        for (int j = c; j >= p; --j)
        {
            for (int k = 1; 1LL * p * k * k <= j; ++k)
            {
                f[j] = max(f[j], f[j - p * k * k] + 1LL * k * v);
            }
        }
    }
    cout << f[c];
}
