#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
const int P = 1000000007;
int a[N], st[N];
int main()
{
    string s, l = "([{", r = ")]}";
    cin >> s;
    int n = s.size(), top = 0;
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    long long ans = 0, ways = 1;
    for (int i = 0; i < n; ++i)
    {
        if (l.find(s[i]) != string::npos)
        {
            st[++top] = i;
            continue;
        }
        if (!top)
        {
            cout << "-1 0";
            return 0;
        }
        int j = st[top--], best = INT_MAX, cnt = 0;
        for (int k = 0; k < 3; ++k)
        {
            int v = (s[j] != l[k]) * a[j] + (s[i] != r[k]) * a[i];
            if (v < best)
                best = v, cnt = 1;
            else if (v == best)
                cnt++;
        }
        ans += best;
        ways = ways * cnt % P;
    }
    if (top)
        cout << "-1 0";
    else
        cout << ans << " " << ways;
}
