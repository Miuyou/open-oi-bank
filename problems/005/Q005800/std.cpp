#include <bits/stdc++.h>
using namespace std;
int main()
{
    string a, b;
    cin >> a >> b;
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    int len = max(a.size(), b.size());
    a.resize(len, '0');
    b.resize(len, '0');
    int c = 0, s = 0, t = 0, ans = 0;
    for (int i = 0; i < len; ++i)
    {
        c = (a[i] - '0' + b[i] - '0' + c) / 10;
        s += c;
        t = c ? t + 1 : 0;
        ans = max(ans, t);
    }
    cout << s << " " << ans;
}
