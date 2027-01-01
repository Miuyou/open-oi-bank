#include <bits/stdc++.h>
using namespace std;
bool used[64];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        for (int j = 0; x; ++j, x /= k)
        {
            if (!(x % k))
                continue;
            if (x % k > 1 || used[j])
            {
                puts("No");
                return 0;
            }
            used[j] = 1;
        }
    }
    puts("Yes");
}
