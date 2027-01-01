#include <bits/stdc++.h>
using namespace std;
int c[8020];
int main()
{
    string a, b;
    int k;
    cin >> a >> b >> k;
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    int n = a.size(), m = b.size();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            c[i + j] += (a[i] - '0') * (b[j] - '0');
    for (int i = 0; i < n + m; ++i)
    {
        c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }
    if (k)
    {
        bool tail = false;
        for (int i = 0; i < k - 1; ++i)
            if (c[i])
                tail = true;
        if (c[k - 1] > 5 || (c[k - 1] == 5 && (tail || c[k] % 2)))
        {
            int i = k;
            while (c[i] == 9)
                c[i++] = 0;
            ++c[i];
        }
    }
    int h = max(n + m, k);
    while (h > k && c[h] == 0)
        --h;
    for (int i = h; i >= k; --i)
        cout << c[i];
}
