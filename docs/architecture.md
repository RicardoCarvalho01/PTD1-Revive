# Architecture

```text
Flash client
     |
     | HTTP
     v
+-------------------+
| Crow route layer  |
+---------+---------+
          |
          v
+-------------------+
| Application       |
| services          |
+---------+---------+
          |
          v
+-------------------+
| Repositories      |
+---------+---------+
          |
          v
+-------------------+
| SQLite            |
+-------------------+
```

Application services should not depend directly on Crow. Repositories are
interfaces so unit tests can substitute fakes without requiring persistence.
