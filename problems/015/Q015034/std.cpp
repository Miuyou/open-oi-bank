#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], st[N];
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] > 0)
            st[++t] = i;
        while (a[i] < 0 && t)
        {
            int j = st[t];
            int d = min(a[j], -a[i]);
            a[j] -= d;
            a[i] += d;
            if (!a[j])
                --t;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << abs(a[i]) << (i == n ? '\n' : ' ');
}
