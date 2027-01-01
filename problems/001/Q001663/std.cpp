#include <bits/stdc++.h>
using namespace std;
int s[500010], ans[500010];
int main()
{
    int n, k, x;
    string t;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &x);
        s[i] = s[i - 1] ^ (x % 2);
    }
    cin >> t;
    int p = 0, need = 0;
    for (int i = 1; i < k; ++i)
    {
        need ^= t[i - 1] - '0';
        p++;
        while (p < n && s[p] != need)
            p++;
        if (p == n)
        {
            cout << -1;
            return 0;
        }
        ans[i] = p;
    }
    if ((need ^ (t[k - 1] - '0')) != s[n])
        cout << -1;
    else
    {
        for (int i = 1; i < k; ++i)
            printf("%d ", ans[i]);
        cout << n;
    }
}
