#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    long long m;
    cin >> s >> m;
    long long v = 0, w = 1;
    for (char c : s)
        v = (10 * v + c - '0') % m;
    int ans = 0;
    for (int i = s.size() - 1; i >= 0; --i)
    {
        int x = s[i] - '0';
        for (int j = (i == 0); j < 10; ++j)
            if (j != x && (v + (j - x) * w) % m == 0)
                ++ans;
        w = w * 10 % m;
    }
    cout << ans;
}
