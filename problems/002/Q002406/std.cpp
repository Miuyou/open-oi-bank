#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const int mod = 1000000007;
int s[N];
int main()
{
    int n, f = 0;
    cin >> n;
    s[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        int l = max(0, i - b), r = i - a;
        f = 0;
        if (r >= 0)
        {
            f = s[r];
            if (l)
                f = (f - s[l - 1] + mod) % mod;
        }
        s[i] = (s[i - 1] + f) % mod;
    }
    cout << f;
}
