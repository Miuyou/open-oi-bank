#include <bits/stdc++.h>
using namespace std;
const int M = 1000010;
int cnt[M], ans[M], st[M];
int main()
{
    int n, q, top = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i; j <= n; j += i)
            ++cnt[j];
    }
    for (int i = 1; i <= n; ++i)
    {
        while (top && cnt[st[top]] < cnt[i])
        {
            ans[st[top]] = i;
            --top;
        }
        st[++top] = i;
    }
    while (q--)
    {
        int x;
        cin >> x;
        cout << ans[x] << "\n";
    }
}
