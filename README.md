# Access Control System

## How to build

```sh
PROJECT_NAME=boring_acs
$ git clone https://github.com/yarik64/"${PROJECT_NAME}".git
$ cd ${PROJECT_NAME}
$ git submodule update --init --recursive
$ make build
```

### Build in docker
```sh
$ docker build -t "${PROJECT_NAME}" .
$ docker cp "${PROJECT_NAME}":build/${PROJECT_NAME}.elf .
```

