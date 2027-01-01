#include <bits/stdc++.h>
using namespace std;
int n, a[20];
bool first()
{
    for (int i = 0; i < n; ++i)
    {
        for (int d : {-1, 1})
        {
            int p = i;
            for (int j = 0; j < n; ++j)
            {
                if (a[p] < a[j])
                    return false;
                if (a[p] > a[j])
                    break;
                p = (p + d + n) % n;
            }
        }
    }
    return true;
}
int main()
{
    long long b;
    cin >> n >> b;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    sort(a, a + n);
    int ans = 0;
    do
    {
        long long s = 0;
        for (int i = 0; i < n; ++i)
            s += abs(a[i] - a[(i + 1) % n]);
        if (s <= b && first())
            ++ans;
    } while (next_permutation(a, a + n));
    cout << ans;
}
