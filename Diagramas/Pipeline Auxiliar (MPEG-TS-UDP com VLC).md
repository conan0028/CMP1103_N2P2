```mermaid
flowchart LR
    subgraph TX["Transmissor (GStreamer)"]
        VTS["videotestsrc<br/>is-live=true<br/>pattern=ball"]
        VCF["capsfilter<br/>I420 / 640x360 / 15fps"]
        VCONV["videoconvert"]
        ENC["x264enc<br/>tune=zerolatency<br/>bitrate=500<br/>speed-preset=ultrafast"]
        PARSE["h264parse<br/>config-interval=1"]
        MUX["mpegtsmux"]
        UDP["udpsink<br/>host=IP_RECEPTOR<br/>port=5000"]

        VTS --> VCF --> VCONV --> ENC --> PARSE --> MUX --> UDP
    end

    NET(("Rede Local / Hotspot<br/>MPEG-TS sobre UDP"))

    subgraph RX["Receptor (VLC)"]
        VLC["VLC Media Player<br/>udp://@:5000"]
    end

    UDP --> NET --> VLC
```