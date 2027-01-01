#include <bits/stdc++.h>
using namespace std;
int c[1000010];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        ++c[x];
        m = max(m, x);
    }
    for (int i = 1; i * i <= m; ++i)
        if (m % i == 0)
        {
            --c[i];
            if (m / i != i)
                --c[m / i];
        }
    int k = m;
    while (!c[k])
        --k;
    cout << k << " " << m;
}
