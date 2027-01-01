#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    string a, b;
    cin >> n >> a >> b;
    int h = 0, m = 0, r = 0;
    for (int i = 0; i < n; ++i)
    {
        if (a[i] == '0')
            ++h;
        if (b[i] == '1')
        {
            ++m;
            if (a[i] == '1')
                ++r;
        }
    }
    long long ans = h ? r : 1;
    for (int i = 1; i < h; ++i)
        ans = ans * m % mod;
    cout << ans;
}
