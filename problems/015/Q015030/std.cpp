#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], id[N], val[N], st[N];
int main()
{
    int n, m, t = 0, h = 0;
    long long sum = 0;
    cin >> n >> m;
    while (m--)
    {
        char c;
        cin >> c;
        if (c == 'B')
            st[++h] = t;
        if (c == 'C')
            --h;
        if (c == 'U')
        {
            int x, v;
            cin >> x >> v;
            id[++t] = x;
            val[t] = a[x];
            sum += v - a[x];
            a[x] = v;
        }
        if (c == 'R')
        {
            int p = st[h--];
            while (t > p)
            {
                int x = id[t];
                sum += val[t] - a[x];
                a[x] = val[t--];
            }
        }
        if (c == 'Q')
        {
            int x;
            cin >> x;
            cout << a[x] << " " << sum << "\n";
        }
    }
}
