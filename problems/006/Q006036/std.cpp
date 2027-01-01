#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, k, m, p = 1, ans = 0;
    cin >> a >> k >> m;
    int len = to_string(a).size();
    for (int i = 1; i <= len; ++i)
        p = p * 10 % m;
    a %= m;
    for (; k; k >>= 1)
    {
        if (k & 1)
            ans = (ans * p + a) % m;
        a = (a * p + a) % m;
        p = p * p % m;
    }
    cout << ans;
}
