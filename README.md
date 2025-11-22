### Run Project

Create `build` dir and move

```bash
mkdir build && cd build
```

Run cmake command

```bash
cmake ../
```

Run make command

```bash
make
```

It will give you an executable

```bash
./mysql-crud
```

Move to port:`5555`

```bash
http://localhost:5555/v1/users
```

<br/>

#### Create User

- URL: http://localhost:5555/v1/users
- Method: `POST`
- Body :

```json
{
  "name": "Karan Sharma",
  "email": "sharmakaran@3243@gmail.com",
  "age": 20
}
```

- Response:

```json
{
  "message": "User Created"
}
```

![Create User Image](image/userCreate.png)

<br/>

#### Get User

- URL: http://localhost:5555/v1/users/1
- Method: `GET`
- Path Parameter: `userId`
- Response:

```json
{
  "message": "User found",
  "data": {
    "age": 21,
    "email": "kumawatvipin066@gmail.com",
    "id": "1",
    "name": "Vipin"
  }
}
```

![Get User Image](image/userGet.png)

<br/>

#### Get All User

- URL: http://localhost:5555/v1/users
- Method: `GET`
- Response:

```json
{
  "message": "Users found",
  "users": [
    {
      "age": 21,
      "email": "kumawatvipin066@gmail.com",
      "name": "Vipin",
      "id": "1"
    },
    {
      "age": 22,
      "email": "avvk@gmail.com",
      "name": "Avvk Kumawat",
      "id": "2"
    }
  ]
}
```

![Get All User Image](image/allUser.png)
![Get All User Image](image/mysqlAll.png)

<br/>

#### Update User

- URL: http://localhost:5555/v1/users/1
- Method: `PUT`
- Path Parameter: `userId`
- Response:

```json
{
  "message": "User updated"
}
```

![Update User Image](image/putUser.png)
![Update User Image](image/putUserSql.png)

<br/>

#### Delete User

- URL: http://localhost:5555/v1/users/1
- Method: `Delete`
- Path Parameter: `userId`
- Response:

```json
{
  "message": "User deleted"
}
```

![Delete User Image](image/deleteUser.png)
![Delete User Image](image/deleteUserSql.png)
