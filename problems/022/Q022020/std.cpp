#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], l[N], st[N];
long long cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int top = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        while (top && a[st[top]] < a[i])
            --top;
        l[i] = top ? st[top] : 0;
        st[++top] = i;
    }
    top = 0;
    for (int i = n; i; --i)
    {
        while (top && a[st[top]] <= a[i])
            --top;
        int r = top ? st[top] : n + 1;
        cnt[a[i]] += 2LL * (i - l[i]) * (r - i) - 1;
        st[++top] = i;
    }
    long long total = 1LL * n * n;
    for (int v = 1; v <= m; ++v)
    {
        long long g = gcd(total, cnt[v]);
        cout << cnt[v] / g << " " << total / g << "\n";
    }
}
