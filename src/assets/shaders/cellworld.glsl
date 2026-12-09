@vs world_vs
layout(binding=0) uniform world_vs_params {
    vec2 screen_size;
    vec2 quad_pos;
    vec2 quad_size;
};

layout(location=0) in vec2 pos;
out vec2 uv;

void main() {
    vec2 pixel_pos = quad_pos + pos * quad_size;
    vec2 ndc = (pixel_pos / screen_size) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
    uv = pos;
}
@end

@fs world_fs
layout(binding=0) uniform utexture2D world_tex;
@sampler_type world_smp nonfiltering
layout(binding=1) uniform sampler world_smp;

in vec2 uv;
out vec4 frag_color;

void main() {
    ivec2 cell_coord = ivec2(uv * 1024.0);
    uvec2 raw = texelFetch(usampler2D(world_tex, world_smp), cell_coord, 0).rg;

    uint mat = raw.r & 0xFFu;
    if (mat == 0u) {
        discard;
    }

    if (mat == 1u) {
        frag_color = vec4(0.15, 0.15, 0.18, 1.0);
    } else if (mat == 2u) {
        frag_color = vec4(0.42, 0.44, 0.48, 1.0);
    } else if (mat == 3u) {
        frag_color = vec4(0.45, 0.30, 0.18, 1.0);
    } else if (mat == 4u) {
        frag_color = vec4(0.88, 0.78, 0.45, 1.0);
    } else if (mat == 5u) {
        frag_color = vec4(0.15, 0.50, 0.90, 0.85);
    } else {
        frag_color = vec4(1.0, 0.0, 1.0, 1.0);
    }
}
@end

@program world world_vs world_fs
