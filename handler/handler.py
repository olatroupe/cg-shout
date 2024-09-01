import os
import time
import re
import subprocess

TAG_RE = re.compile(r'<[^>]+>')

from bridge import bridge
from unidecode import unidecode
fileName = 'socket.txt'
def to_hex(color):
    a = hex(color).replace("0x","") 
    while(len(a)!=4):
        a = "0" + a
    return a

def rgb_to_rgb565(rgb_tuple):
    r = rgb_tuple[0]
    g = rgb_tuple[1]
    b = rgb_tuple[2]
    return (int(r/255*31)<<11)|(int(g/255*63)<<5) | int(b/255*31)
def hex_to_rgb(hex):
  return tuple(int(hex[i:i+2], 16) for i in (0, 2, 4))
def convert_color(color):
    if(color=="" or "font-style" in color):
        return rgb_to_rgb565(hex_to_rgb("777777"))
    color = color.replace("color : ","").replace("color: ","").replace("color :","").replace(";","")
    if(color == "green"):
        return rgb_to_rgb565(hex_to_rgb("008000"))
    if(color == "blue"):
        return rgb_to_rgb565(hex_to_rgb("0000ff"))
    return rgb_to_rgb565(hex_to_rgb(color.replace("#","")))
def send_message(message):
    f = open("socket_out.txt", "w")
    f.write(message)
    f.close()
def handle_event(message,bridge):
    message_split = message.replace("\n","").split("␝")
    instruction = message_split[0]

    if(instruction == "AUTH"):
        username = message_split[1]
        password = message_split[2]
        print(f"Auth as {username} with password {password}")
        result = bridge.auth(username, password)
        print(result)
        send_message(result)
    if(instruction == "REFRESH"):
        channel = message_split[1]
        print("Refreshing messages from ",channel,"...")
        mess = bridge.get_messages(channel)
        messages = ""
        for i in range(-15,0):
            current_color = convert_color(mess['messages'][i]['groupcss'])
            current_message = to_hex(current_color)+ mess['messages'][i]['author']+chr(0x1f) + unidecode(mess['messages'][i]['content'])
            current_message = current_message.replace("<img src=\"https://www.planet-casio.com/images/smileys/sad.gif\">",":(")
            current_message = current_message.replace("<img src=\"https://www.planet-casio.com/images/smileys/lol.gif\">",":lol:")
            current_message = TAG_RE.sub('', current_message)
            a = current_message
            current_message = current_message[:50]
            if(a != current_message):
                current_message = current_message + " ..."
            messages = messages + current_message + "␝"
        send_message(messages)
    if(instruction == "POST"):
        message = message_split[1]
        channel = message_split[2]
        print("Post ",message, " to ",channel)
        bridge.post_message(message,channel)
        
    

def wait_for_event(bridge):
    while(not os.path.exists(fileName)):
        pass
    with open(fileName, 'r') as f:
        message = f.read()
        os.remove(fileName) 
        handle_event(message,bridge)
   
def main():
    subprocess.Popen(["/usr/local/bin/fxlink","-sivw"])
    br = bridge()
    while(True):
        wait_for_event(br)

main()