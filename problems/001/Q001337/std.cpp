#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    set<int> zero = {0, n + 1};
    long long ans = 0;
    for (int i = 1, k = 0; i <= n; ++i)
    {
        if (s[i - 1] == '.')
        {
            k = 0;
            zero.insert(i);
        }
        else
            ans += ++k;
    }
    while (q--)
    {
        int i;
        char c;
        cin >> i >> c;
        if ((s[i - 1] == '.') != (c == '.'))
        {
            if (c != '.')
                zero.erase(i);
            auto it = zero.lower_bound(i);
            long long d = 1LL * (i - *prev(it)) * (*it - i);
            if (c == '.')
            {
                zero.insert(i);
                ans -= d;
            }
            else
                ans += d;
        }
        s[i - 1] = c;
        cout << ans << '\n';
    }
}
