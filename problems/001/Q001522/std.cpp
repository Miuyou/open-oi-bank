#include <bits/stdc++.h>
using namespace std;
int b[5010], d[5010], a[5010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    for (int i = n; i >= 1; --i)
    {
        int p = i - d[i];
        if (p < i && b[p] == b[p + 1])
        {
            cout << "NO";
            return 0;
        }
        a[i] = b[p];
        for (int j = p; j < i; ++j)
            b[j] = b[j + 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << a[i];
    }
}
