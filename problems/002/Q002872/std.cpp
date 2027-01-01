#include <bits/stdc++.h>
using namespace std;
int sum[5010];
int main()
{
    string s, t;
    cin >> s >> t;
    int p = t.find('*'), n = s.size();
    string a = t.substr(0, p), b = t.substr(p + 1);
    int m = b.size(), ans = 0;
    for (int i = n - 1; i >= 0; --i)
    {
        sum[i] = sum[i + 1];
        if (i + m <= n && !s.compare(i, m, b))
            ++sum[i];
    }
    for (int i = 0; i + p <= n; ++i)
        if (!s.compare(i, p, a))
            ans += sum[i + p];
    cout << ans;
}
