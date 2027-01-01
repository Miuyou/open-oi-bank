#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, ans;
    cin >> s;
    int n = s.size();
    long long a = 0, b = 0, carry = 0;
    for (int j = 1; j <= n; ++j)
    {
        long long x = s[j - 1] - '0';
        a += x * j;
        b += x * j * (j + 1) / 2;
    }
    for (int k = 0; k < n; ++k)
    {
        carry += k * a + b;
        ans += char('0' + carry % 10);
        carry /= 10;
        int j = n - k;
        long long x = s[j - 1] - '0';
        a -= x * j;
        b -= x * j * (j + 1) / 2;
    }
    while (carry)
    {
        ans += char('0' + carry % 10);
        carry /= 10;
    }
    while (ans.size() > 1 && ans.back() == '0')
        ans.pop_back();
    reverse(ans.begin(), ans.end());
    cout << ans;
}
