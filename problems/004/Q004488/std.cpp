#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int h[N], st[N];
long long f[N], dif[N];
void scan(int first, int end, int d)
{
    int top = 0;
    st[0] = first - d;
    for (int i = first; i != end; i += d)
    {
        while (top && h[st[top]] >= h[i])
            --top;
        int p = st[top];
        f[i] = f[p] + 1LL * abs(i - p) * h[i];
        dif[i] -= d * f[i];
        st[++top] = i;
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j)
            h[j] = s[j - 1] == '.' ? h[j] + 1 : 0;
        scan(1, m + 1, 1);
        scan(m, 0, -1);
    }
    for (int i = 1; i < m; ++i)
    {
        dif[i] += dif[i - 1];
        cout << dif[i] << (i + 1 < m ? ' ' : '\n');
    }
}
