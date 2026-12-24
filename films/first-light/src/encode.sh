A="-color_primaries bt709 -color_trc bt709 -colorspace bt709 -c:a aac -b:a 192k -movflags +faststart"
ffmpeg -v error -y -i v/pic.mkv -i voice.wav -map 0:v -map 1:a -t 77 -c:v libx264 -preset medium -crf 17 -tune film -profile:v high -pix_fmt yuv420p $A out/first_light_hd.mp4
ffmpeg -v error -y -i v/pic.mkv -i voice.wav -map 0:v -map 1:a -t 77 -vf hqdn3d=1.2:1.2:3:3 -c:v libx264 -preset medium -b:v 4700k -maxrate 9500k -bufsize 14000k -profile:v high -pix_fmt yuv420p $A out/first_light_wechat.mp4
