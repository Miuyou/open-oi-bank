#include <bits/stdc++.h>
using namespace std;
string solve(string a, string b, const string &c, int p)
{
    if (a[p] < b[p])
        swap(a, b);
    int n = a.size();
    for (int i = p + 1; i < n; ++i)
        if (c[i] == '1' && a[i] > b[i])
            swap(a[i], b[i]);
    string ans(n, '0');
    int carry = 0;
    for (int i = n - 1; i >= 0; --i)
    {
        int x = a[i] - b[i] - carry;
        carry = x < 0;
        if (carry)
            x += 10;
        ans[i] = '0' + x;
    }
    return ans;
}
int main()
{
    int n;
    string a, b, c;
    cin >> n >> a >> b >> c;
    int p = 0;
    while (p < n && a[p] == b[p])
        ++p;
    if (p == n)
    {
        cout << 0 << "\n";
        return 0;
    }
    string ans = solve(a, b, c, p);
    if (c[p] == '1')
    {
        swap(a[p], b[p]);
        ans = min(ans, solve(a, b, c, p));
    }
    cout << ans.substr(ans.find_first_not_of('0')) << "\n";
}
