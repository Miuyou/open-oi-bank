#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const int mod = 1000000007;
long long s[N];
int p[N];
int main()
{
    int n, l = 0, r = 0, f = 0;
    long long a, b;
    cin >> n >> a >> b;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
        while (l < i && s[l] < s[i] - b)
            l++;
        while (r < i && s[r] <= s[i] - a)
            r++;
        f = 0;
        if (l < r)
        {
            f = p[r - 1];
            if (l)
                f = (f - p[l - 1] + mod) % mod;
        }
        p[i] = (p[i - 1] + f) % mod;
    }
    cout << f;
}
