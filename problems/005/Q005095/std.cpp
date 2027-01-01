#include <bits/stdc++.h>
using namespace std;
int main()
{

    int n;
    long long k;
    cin >> n >> k;
    priority_queue<int, vector<int>, greater<int>> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        q.push(x);
        k += x;
        if (k < 0)
        {
            k -= q.top();
            q.pop();
        }
    }
    cout << q.size() << " " << k;
}
