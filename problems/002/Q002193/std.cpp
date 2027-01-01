#include <bits/stdc++.h>
using namespace std;
int a[1000020];
int main()
{
    int n, m = 0;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int k = s.size();
        for (int i = 0; i < k; ++i)
            a[i] += s[k - 1 - i] - '0';
        m = max(m, k);
    }
    for (int i = 0; i < m; ++i)
    {
        a[i + 1] += a[i] / 10;
        a[i] %= 10;
        if (i + 1 == m && a[m])
            m++;
    }
    while (m > 1 && !a[m - 1])
        m--;
    for (int i = m - 1; i >= 0; --i)
        cout << a[i];
}
