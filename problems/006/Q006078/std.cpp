#include <bits/stdc++.h>
using namespace std;
const int N = 5000010;
int f[N];
vector<int> p;
long long a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
        {
            p.push_back(i);
            f[i] = i - 1;
        }
        a[i] = a[i - 1] + f[i];
        for (int x : p)
        {
            if (x > n / i)
                break;
            if (i % x == 0)
            {
                f[i * x] = f[i] * x;
                break;
            }
            f[i * x] = f[i] * (x - 1);
        }
    }
    long long ans = 0;
    for (int x : p)
        ans += a[n / x];
    cout << ans;
}
