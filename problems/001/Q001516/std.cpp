#include <bits/stdc++.h>
using namespace std;
int a[5010], p[5010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> a[i] >> b;
        int j = i;
        while (j > 1 && (a[p[j - 1]] > a[i] || (b && a[p[j - 1]] == a[i])))
        {
            p[j] = p[j - 1];
            --j;
        }
        p[j] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << p[i];
    }
}
