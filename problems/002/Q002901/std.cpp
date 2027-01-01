#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int e[N];
int main()
{
    string s;
    cin >> s;
    int n = s.size(), mx = 0;
    for (int i = 1; i < n; i += 2)
        s[i] = s[i] == '0' ? '1' : '0';
    long long ans = 0;
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 0 : min(e[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k])
            ++k;
        e[i] = k;
        ans += k;
        mx = max(mx, 2 * k);
        if (i + k - 1 > r)
        {
            l = i - k;
            r = i + k - 1;
        }
    }
    cout << ans << " " << mx;
}
