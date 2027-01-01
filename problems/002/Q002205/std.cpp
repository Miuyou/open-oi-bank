#include <bits/stdc++.h>
using namespace std;
int a[1000020];
int main()
{
    int n, m = 0;
    cin >> n;
    while (n--)
    {
        char op;
        string s;
        cin >> op >> s;
        int k = s.size();
        m = max(m, k);
        for (int i = 0; i < k; ++i)
        {
            int x = s[k - 1 - i] - '0';
            a[i] += op == '+' ? x : -x;
        }
    }
    m += 6;
    for (int i = 0; i < m - 1; ++i)
    {
        int r = (a[i] % 10 + 10) % 10;
        a[i + 1] += (a[i] - r) / 10;
        a[i] = r;
    }
    while (m > 1 && !a[m - 1])
        --m;
    for (int i = m - 1; i >= 0; --i)
        cout << a[i];
}
