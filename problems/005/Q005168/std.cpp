#include <bits/stdc++.h>
using namespace std;
int n, a[200010], b[200010];
int main()
{
    cin >> n;
    int x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = a[i];
        for (int j = i; j > 1 && b[j] < b[j / 2]; j /= 2)
        {
            swap(b[j], b[j / 2]);
            ++x;
        }
    }
    for (int i = n / 2; i; --i)
    {
        int j = i;
        while (j * 2 <= n)
        {
            int k = j * 2;
            if (k < n && a[k + 1] < a[k])
                ++k;
            if (a[k] >= a[j])
                break;
            swap(a[k], a[j]);
            ++y;
            j = k;
        }
    }
    cout << x << " " << y;
}
