#include <bits/stdc++.h>
using namespace std;
int c[1000010];
int main()
{
    int n, p;
    string s;
    cin >> n >> p >> s;
    long long ans = 0;
    if (p == 2 || p == 5)
    {
        for (int i = 0; i < n; ++i)
            if ((s[i] - '0') % p == 0)
                ans += i + 1;
    }
    else
    {
        c[0] = 1;
        int x = 0, t = 1;
        for (int i = n - 1; i >= 0; --i)
        {
            x = (x + (s[i] - '0') * t) % p;
            t = t * 10 % p;
            ans += c[x];
            ++c[x];
        }
    }
    cout << ans;
}
