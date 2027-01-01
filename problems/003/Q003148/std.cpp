#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], b[N], who[N];
vector<int> people, book;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (a[i] != i && !who[a[i]])
        {
            who[a[i]] = i;
            b[i] = a[i];
        }
        else
            people.push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        if (!who[i])
            book.push_back(i);
    int k = people.size();
    for (int i = 0; i < k; ++i)
        b[people[i]] = book[i];
    for (int i = 0; i < k; ++i)
    {
        int x = people[i];
        if (b[x] != x)
            continue;
        if (k >= 2)
            swap(b[x], b[people[(i + 1) % k]]);
        else if (a[x] != x)
            swap(b[x], b[who[a[x]]]);
        else
            swap(b[x], b[x == 1 ? 2 : 1]);
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += a[i] == b[i];
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d%c", b[i], i == n ? '\n' : ' ');
}
