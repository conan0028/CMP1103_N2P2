#ifndef STREAMING_CONFIG_H
#define STREAMING_CONFIG_H

#define DEFAULT_HOST        "127.0.0.1"   /* IP padrão de destino (troque pelo IP do colega na rede) */
#define DEFAULT_PORT        5000          /* Porta UDP padrão */
#define DEFAULT_URI         "file:///home/conan/Videos/sintel_trailer-480p.webm"

/* Formato PCM transmitido: L16 (S16BE) 44.1 kHz estéreo — RFC 3551 */
#define AUDIO_RATE          44100         /* Ex.: 8000 (voz), 44100 (CD), 48000 (DVD/vídeo) */
#define AUDIO_CHANNELS      2             /* 1 = mono, 2 = estéreo */
#define RTP_PAYLOAD_TYPE    96            /* Faixa dinâmica RTP: 96 a 127 */

#endif /* STREAMING_CONFIG_H */