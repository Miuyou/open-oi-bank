#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, ans;
    cin >> s;
    int x = 0, k = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i)
    {
        int v = s[i] <= '9' ? s[i] - '0' : s[i] - 'A' + 10;
        x |= v << k;
        k += 4;
        while (k >= 3)
        {
            ans += '0' + (x & 7);
            x >>= 3;
            k -= 3;
        }
    }
    if (k)
        ans += '0' + x;
    while (ans.size() > 1 && ans.back() == '0')
        ans.pop_back();
    reverse(ans.begin(), ans.end());
    cout << ans;
}
