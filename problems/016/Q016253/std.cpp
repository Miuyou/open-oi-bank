#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
long long p[N], mn[N];
int r[N], st[N], top;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        p[i] += p[i - 1];
    }
    for (int i = n; i >= 0; --i)
    {
        mn[i] = p[i];
        while (top && p[st[top]] <= p[i])
        {
            mn[i] = min(mn[i], mn[st[top]]);
            --top;
        }
        r[i] = top ? st[top] : 0;
        st[++top] = i;
    }
    for (int i = 0; i < n; ++i)
        cout << r[i] << " " << p[i] - mn[i] << "\n";
}
