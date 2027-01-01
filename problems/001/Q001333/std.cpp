#include <bits/stdc++.h>
using namespace std;
long long a[200005];

void byValue(long long *p, int d, int x)
{
    p += d;
    *p += x;
}
void byRef(long long *&p, int d, int x)
{
    p += d;
    *p += x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    long long *p = a;
    while (q--)
    {
        char t;
        int d, x;
        cin >> t >> d >> x;
        if (p - a + d < 0 || p - a + d >= n)
            continue;
        if (t == 'V')
            byValue(p, d, x);
        else
            byRef(p, d, x);
    }
    cout << p - a + 1 << '\n';
    for (int i = 0; i < n; ++i)
    {
        if (i)
            cout << ' ';
        cout << a[i];
    }
}
