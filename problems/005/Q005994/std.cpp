#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    long long m;
    cin >> s >> m;
    long long f = 0, ans = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        f = (f * 10 + 1LL * (i + 1) * (s[i] - '0')) % m;
        ans = (ans + f) % m;
    }
    cout << ans;
}
