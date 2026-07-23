import threading
import requests  


class Download:
    def download(self,url,callback_word_counter):
        print(f"线程编号：{threading.get_ident()}开始下载：{url}")
        response = requests.get(url)
        response.encoding = 'utf-8'
        callback_word_counter(url,response.text)#调用回调函数u

    def start_download(self,url,callback_word_counter):
        # self.download(url,callback_word_counter)
        thread = threading.Thread(target=self.download,args=(url,callback_word_counter))
        thread.start()
        
def word_count(url,result):
    """
    普通函数，用于回调
    """
    print(f"{url:}{len(result)}-->{result[:5]}")
    

def main():
    download = Download()
    download.start_download('http://0.0.0.0:8000/novel1.txt',word_count)
    download.start_download('http://0.0.0.0:8000/novel2.txt',word_count)
    download.start_download('http://0.0.0.0:8000/novel3.txt',word_count)