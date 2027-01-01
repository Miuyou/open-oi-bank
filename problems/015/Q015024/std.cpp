#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int st[N], c[N];
long long w[N];
int main()
{
    int n, t = 0;
    string s;
    cin >> n >> s;
    s = " " + s;
    long long cnt = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '(' || s[i] == '[')
        {
            st[++t] = i;
            continue;
        }
        char x = s[i] == ')' ? '(' : '[';
        if (!t || s[st[t]] != x)
        {
            t = 0;
            continue;
        }
        int p = st[t--];
        c[i] = c[p - 1] + 1;
        w[i] = w[p - 1] + 1LL * (i - p + 1) * c[i];
        cnt += c[i];
        ans += w[i];
    }
    cout << cnt << " " << ans;
}
