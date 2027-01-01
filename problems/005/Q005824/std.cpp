#include <bits/stdc++.h>
using namespace std;
long long count0(long long n)
{
    if (n < 0)
        return 0;
    string s = to_string(n);
    long long t = 1, ans = 0;
    for (int i = 1; i < (int)s.size(); ++i)
        t *= 5;
    for (char c : s)
    {
        int x = c - '0';
        ans += t * ((x + 1) / 2);
        if (x % 2)
            return ans;
        t /= 5;
    }
    return ans + 1;
}
int main()
{
    long long l, r;
    cin >> l >> r;
    long long k = count0(l - 1), c = count0(r) - k;
    if (!c)
    {
        cout << "0 -1";
        return 0;
    }
    string s;
    do
    {
        s += char('0' + k % 5 * 2);
        k /= 5;
    } while (k);
    reverse(s.begin(), s.end());
    cout << c << " " << s;
}
