This is an HTTP server that uses D++. It listens to requests and if they come from top.gg, handles them as a vote, otherwise tries to pull the requested resource from `resources/`.

### Running

#### Compiling

Simply create a build directory from the directory the readme is in:

    mkdir build
    cd build

With CMake, generate the compilation files and build with make:

    cmake ..
    make -j

This assumes that Henifig has already been built by Guiding Light and FMT exists in a searchable path.

#### Configuring

Before listening, you need to create a configuration file near this README, called `config.hfg`. Create one and put this in:

```hfg
/TOPGG_WEBHOOK_LISTEN_IP\ | "(string) The IP to listen on, 0.0.0.0 binds to every local IP, works for me."
/TOPGG_WEBHOOK_LISTEN_PORT\ | "(integer) The port to listen on."
/TOPGG_WEBHOOK_LISTEN_PORT_DEV\ | "(integer) Same thing, used in dev mode (launch the server with --dev)."
/TOPGG_BOT_WEBHOOK_SECRET\    | "(string) Your bot's webhook secret on top.gg, starting with whs_"
/TOPGG_SERVER_WEBHOOK_SECRET\ | "(string) Your server's webhook secret on top.gg, starting with whs_"
/TOPGG_WEBHOOK_LINK\ | "(string) The Discord webhook link to send messages about each vote to."
```

#### Launching

From the build directory, simply run:

    ./topgg_listener
