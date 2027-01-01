#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, m, a[N], b[N];
int get(int s[])
{
    for (int i = 0; i < n; ++i)
        scanf("%d", &s[i]);
    s[n] = s[0] + m;
    for (int i = 0; i < n; ++i)
        s[i] = s[i + 1] - s[i];
    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n)
    {
        int x = s[(i + k) % n], y = s[(j + k) % n];
        if (x == y)
        {
            k++;
            continue;
        }
        if (x > y)
        {
            i += k + 1;
            if (i == j)
                i++;
        }
        else
        {
            j += k + 1;
            if (j == i)
                j++;
        }
        k = 0;
    }
    return min(i, j);
}
int main()
{
    cin >> n >> m;
    int x = get(a), y = get(b);
    for (int i = 0; i < n; ++i)
        if (a[(x + i) % n] != b[(y + i) % n])
        {
            cout << i + 1;
            return 0;
        }
    cout << 0;
}
