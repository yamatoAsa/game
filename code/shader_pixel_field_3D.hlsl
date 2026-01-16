// 3D描画用ピクセルシェーダー [shader_pixel_3D.hlsl]

cbuffer PS_CONSTANT_BUFFER : register(b0)
{
    float4 diffuse_color;
};


cbuffer PS_CONSTANT_BUFFER : register(b1)
{
    float4 ambient_color;
};

cbuffer PS_CONSTANT_BUFFER : register(b2)
{
    float4 directional_world_vector;
    float4 directional_color;
};

cbuffer PS_CONSTANT_BUFFER : register(b3)
{
    float3 eye_posW;
    float specular_power = 30.0f;
    float4 specular_color = { 0.1, 0.1, 0.1, 1.0 };
};

struct PointLight
{
    float3 posW;
    float range;
    float4 color;
    
    // float SpecularPower;
    // float4 SpecularColor;
};


cbuffer PS_CONSTANT_BUFFER : register(b4)
{
    PointLight point_light[4];
    int pointlight_count;
    float3 point_light_dummy;
   
    /*
    float3 pointlight_posW = {0.0f,2.0f, 0.0f };
    float pointlight_range = 3.0f;
    float4 pointlight_color = { 1.0, 1.0, 1.0, 1.0 };
    */
};

struct PS_IN
{
    float4 posH : SV_POSITION; // システム定義の頂点位置（クリップ空間座標）
    float4 posW : POSITION0;
    float4 posLightWVP : POSITION1;
    float4 normalW : NORMAL0;
    float4 blend : COLOR0;
    float2 uv : TEXCOORD0;
};

Texture2D tex; // テクスチャ
Texture2D tex0 : register(t0); // テクスチャ
Texture2D tex1 : register(t1); // テクスチャ

SamplerState samp; // テクスチャサンプラ

float4 PS_Main(PS_IN pi) : SV_TARGET
{
    //UVを下降してテクスチャを回転するサンプルコード
    //float2 uv = pi.uv * 2.0f; //反復のテクスチャの大きさを変えることができる
    float2 uv;
    float angle = 3.14159f * 45 / 180.0f;
    uv.x = pi.uv.x * cos(angle) + pi.uv.y * sin(angle);
    uv.y = -pi.uv.x * sin(angle) + pi.uv.y * cos(angle);
    
    //2枚のテクスチャをブレンドパラメーターを元にブレンドするサンプルコード
    float4 tex_color = tex0.Sample(samp, pi.uv) * pi.blend.g + tex1.Sample(samp, pi.uv) * pi.blend.r;
    
            //材質の色
    float3 material_color = tex_color.rgb * diffuse_color.rgb;
    
    //並行光源
    float4 normalW = normalize(pi.normalW);
    float dl = max(0, dot(-directional_world_vector, normalW));
    //float dl = (dot(-directional_world_vector, normalW) + 1.0f) * 0.5f; //裏側もグラデーションかかる
    float3 diffuse = material_color * directional_color.rgb * dl;
    
    //環境光(アンビエントライト)
    float3 ambient = material_color * ambient_color.rgb;
    //float3 ambient {0.0f,0.0f,0.0f};
    
    //スペキュラ
    float3 toEye = normalize(eye_posW - pi.posW.xyz);
    float3 r = reflect(directional_world_vector, normalW).xyz;
    float t = pow(max(dot(r, toEye), 0.0f), specular_power);
    float3 specular = diffuse_color * t;
    
    
    //最終カラー
    //float alpha = tex.Sample(samp, pi.uv).a * pi.color.a * diffuse_color.a;
    float3 color = ambient + diffuse + specular;
    
    for (int i = 0; i < pointlight_count; i++)
    {
        float3 lightToPixel = pi.posW.xyz * point_light[i].posW;
        float D = length(pi.posW.xyz - point_light[i].posW);
        float A = pow(max(1.0f - 1.0f / point_light[i].range * D, 0.0f), 2.0f);
        
            //並行光源
        //float4 normalW = normalize(pi.normalW);
        float dl = max(0, dot(normalize(lightToPixel), normalW.xyz));
    //float dl = (dot(-directional_world_vector, normalW) + 1.0f) * 0.5f; //裏側もグラデーションかかる
        float3 diffuse = material_color * directional_color.rgb * dl;
      
        float3 r = reflect(normalize(lightToPixel), normalW.xyz).xyz;
        float t = pow(max(dot(r, toEye), 0.0f), specular_power);
        float3 specular = point_light[i].color.rgb * t;
        
        color += point_light[i].color.rgb * t;
    }
    
        //　影の計算
    float2 shadowmap_uv = pi.posLightWVP.xy / pi.posLightWVP.w;
    shadowmap_uv = shadowmap_uv * float2(0.5f, -0.5f) + 0.5f;
    
    float depthmap_z = tex1.Sample(samp, shadowmap_uv).r;
    
    float shadowmap_z = pi.posLightWVP.z / pi.posLightWVP.w;
    
    if (shadowmap_z > depthmap_z)
    {
        color * 0.5f;
    }
    
    return float4(color, 1.0f);
    
    // return pi.color;
    //return tex.Sample(samp, uv);
    
    //return tex.Sample(samp, pi.uv);


    // return tex_color * pi.directional;
    //return tex0.Sample(samp, pi.uv) * pi.color.g + tex1.Sample(samp, pi.uv) * pi.color.r; //2枚のテクスチャを組み合わせて表示する
    //return tex.Sample(samp, pi.uv) * 0.5f + tex.Sample(samp, uv) * 0.5f;// 重複で反復感を軽減できる // pi.color;
    //return tex.Sample(samp, uv) * 0.5f + tex.Sample(samp, pi.uv) * 0.5f; //角度と重複で反復感を軽減
}
