#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, id = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long take = 0;
    bool win = false;
    for (int i = n; i; --i)
        if (a[i])
        {
            id = i;
            take = a[i] - win;
            win = take > 0;
        }
    if (!win)
        cout << -1;
    else
        cout << id << " " << take;
}
