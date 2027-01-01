#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a, m;
    string s;
    cin >> n >> a >> m >> s;
    long long w = a % m, ans = 1 % m;
    for (int i = n - 1; i >= 0; --i)
    {
        long long p = 1 % m, sum = 0;
        for (int d = 0; d < 10; ++d)
        {
            if ((s[i] == '?' || s[i] == '0' + d) && (i || n == 1 || d))
                sum += p;
            p = p * w % m;
        }
        ans = ans * (sum % m) % m;
        w = p;
    }
    cout << ans;
}
