#include <bits/stdc++.h>
using namespace std;
int diff[500010];
int main()
{
    int q, rmax = 0;
    cin >> q;
    for (int i = 0; i < q; ++i)
    {
        int l, r, d;
        cin >> l >> r >> d;
        diff[l] += d;
        diff[r + 1] -= d;
        rmax = max(rmax, r);
    }
    int sum = 0, carry = 0;
    string ans;
    for (int i = 1; i <= rmax; ++i)
    {
        sum += diff[i];
        int x = sum + carry;
        ans += '0' + x % 10;
        carry = x / 10;
    }
    while (carry)
    {
        ans += '0' + carry % 10;
        carry /= 10;
    }
    reverse(ans.begin(), ans.end());
    cout << ans << "\n";
}
