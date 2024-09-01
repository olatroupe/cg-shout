# CG Shout - Planète Casio shoutbox client for Casio Graph-90+E

CG Shout is a Graph 90+E client for the [Planète Casio](https://www.planet-casio.com/Fr) shoutbox. 
The add-in communicates via USB to a computer connected to Internet ; a Python script handles the requests and the connection beetween the calculator and the shoutbox.

## How to use

**Step 1 : Compile the project**

You can build the add-in in the cg-shout-addin folder with the FxSDK or use the g3a pre-built.

**Step 2 : Connect the calculator to the computer**

Connect your calculator to your computer via USB.
Go to the handler folder and start the handler :

```bash
cd handler
python3 handler.py
```
You can now start the add-in on the calculator.

**Step 3 : Authenticate**

You can authenticate on the calculator with your Planète Casio login.

**Step 4 : Enjoy !**

By default you arrive on the #hs channel. You can change current channel by pressing F1 ... F3.

You can write a message and send it via [EXE]. 

To exit, press [EXIT] key.