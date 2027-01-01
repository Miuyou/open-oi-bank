#include <bits/stdc++.h>
using namespace std;
int a[4010], p[4010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = n; i >= 1; --i)
    {
        swap(a[i], a[p[i]]);
        int j = i;
        for (int k = i + 1; k <= n; ++k)
            if (a[k] < a[j])
                j = k;
        if (j != p[i])
        {
            cout << "NO";
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << a[i];
    }
}
