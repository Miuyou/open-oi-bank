#include <bits/stdc++.h>
using namespace std;
int c[400010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        ++c[x];
    }
    for (int i = 1;; ++i)
    {
        if (c[i] % (i + 1))
        {
            cout << i;
            break;
        }
        c[i + 1] += c[i] / (i + 1);
    }
}
