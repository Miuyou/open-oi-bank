#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
long long s[N];
int b[30];
int main()
{
    int n, m = 1;
    long long k, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
        if (x < 0)
            b[++m] = i;
    }
    b[m + 1] = n + 1;
    for (int u = 1; u < m; ++u)
        for (int v = u + 1; v <= m; ++v)
        {
            int i = b[u];
            for (int j = b[v]; j < b[v + 1]; ++j)
            {
                while (i < b[u + 1] && s[i] < s[j] - k)
                    i++;
                ans += b[u + 1] - i;
            }
        }
    cout << ans;
}
