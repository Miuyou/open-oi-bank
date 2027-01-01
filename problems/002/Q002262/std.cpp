#include <bits/stdc++.h>
using namespace std;
int a[500010];
bool used[500010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= k; ++i)
    {
        scanf("%d", &a[i]);
        used[a[i]] = true;
    }
    set<int> s;
    for (int i = 1; i <= n; ++i)
        if (!used[i])
            s.insert(i);
    for (int i = k; i >= 1; --i)
    {
        s.insert(a[i]);
        auto it = s.upper_bound(a[i]);
        if (it == s.end())
            continue;
        a[i] = *it;
        s.erase(it);
        it = s.begin();
        for (int j = i + 1; j <= k; ++j)
            a[j] = *it++;
        for (int j = 1; j <= k; ++j)
            printf("%d%c", a[j], j == k ? '\n' : ' ');
        return 0;
    }
    cout << "-1\n";
}
