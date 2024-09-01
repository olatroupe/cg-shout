import requests as r

class bridge:
    def __init__(self):
        self.session = r.Session()
        self.auth_token = "UNDEFINED_TOKEN"

    def auth(self,username:str, password:str):
        req = self.session.get("https://www.planet-casio.com/Fr/compte").text
        ctrf_token_index = req.index("_token")
        ctrf_token = req[ctrf_token_index+29:ctrf_token_index+69]
        post_req = self.session.post("https://www.planet-casio.com/Fr/compte", data = {
            "token": ctrf_token,
            "username": username,
            "password":password,
            "usecookies":"off",
            "redirection":"https://www.planet-casio.com/Fr"
        })
        if("boite_de_reception" in post_req.text):
            return "AUTH_OK"
        else:
            return "AUTH_ERROR"
    
    def post_message(self,message:str,channel:str):
        self.session.post("https://www.planet-casio.com/Fr/shoutbox/api/post", data = {
            "message": message,
            "channel": channel
        })
    def get_messages(self,channel:str):
        return self.session.get("https://www.planet-casio.com/Fr/shoutbox/api/read?channel="+channel).json()