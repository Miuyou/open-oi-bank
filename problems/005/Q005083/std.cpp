#include <bits/stdc++.h>
using namespace std;
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    int n, k;
    cin >> n >> k;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        q.push(x);
        if (i > k)
        {
            sum += q.top();
            q.pop();
        }
        if (i >= k)
            cout << q.top() << " " << sum << "\n";
    }
}
