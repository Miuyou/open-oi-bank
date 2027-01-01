#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], st[N];
pair<int, int> ans[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ans[i] = {-1, 0};
    }
    a[n + 1] = -1;
    for (int i = 1; i <= n + 1; ++i)
    {
        while (top && a[st[top]] >= a[i])
        {
            int x = st[top--], l = st[top] + 1;
            ans[i - l] = max(ans[i - l], make_pair(a[x], -l));
        }
        st[++top] = i;
    }
    for (int i = n - 1; i; --i)
        ans[i] = max(ans[i], ans[i + 1]);
    for (int i = 1; i <= n; ++i)
        cout << ans[i].first << ' ' << -ans[i].second << '\n';
}
