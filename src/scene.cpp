#include "scene.hpp"
#include "colorv2.hpp"
#include "shape.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
// #include <iostream>

Scene::Scene(float ambient, float specular_intensity, float specular_power, Vector light_pos, sRGB background_color, const Camera &camera) :
    ambient(ambient), specular_intensity(specular_intensity), specular_power(specular_power),
    light_pos(light_pos), background_color(background_color), camera(camera)
    {}

Scene::Scene() : Scene(0.3f, 1.0f, 5.0f, {}, {255, 255, 255}, {{0, 0, 0}, 512, 512}) {};

const float SHADOW_MAX_T = 0.99999f;

bool Scene::in_shadow(Vector pt) const {
    Vector delta = pt - this->light_pos;
    Ray r = Ray(this->light_pos, delta);

    // TODO: get rid of auto
    for(auto i = this->shapes.begin(); i != this->shapes.end(); ++i) {
        std::optional<Ray> col = (*i)->collide(r);
        if(col) {
            // check to make sure collision is in front of the point in question
            float t = r.time_at_point(col->pos);
            if(t < SHADOW_MAX_T) return true;
        }
    }
    return false;
}

const float REFL_EPSILON = 0.00001f;
const int MAX_REFLECTIONS = 10;

sRGB Scene::ray_color_helper(Ray r, int depth) const {
    if(depth >= MAX_REFLECTIONS) {
        // std::cout << "max depth" << std::endl;
        return {0, 0, 0};
    }
    float closest_t = INFINITY;
    int closest_idx = -1;
    Ray closest_ray = {};

    for(size_t i = 0; i < this->shapes.size(); ++i) {
        std::optional<Ray> col = this->shapes[i]->collide(r);
        if(!col) continue;

        float t = r.time_at_point(col->pos);
        if(t < closest_t) {
            closest_t = t;
            closest_idx = static_cast<int>(i);
            closest_ray = col.value();
        }
    }

    if(closest_idx == -1) return this->background_color;

    const std::unique_ptr<Shape> &s = this->shapes[closest_idx];
    sRGB shape_color = s->color;
    float refl = s->reflectivity;
    bool shadow = this->in_shadow(closest_ray.pos);

    float ambs = this->ambient_strength(refl);
    float difs = this->diffuse_strength(closest_ray, refl);
    float spcs = this->specular_strength(closest_ray, r.vel);

    // FIXME: maybe do these in sRGBf to avoid rounding errors
    sRGB amb = shape_color * ambs;
    sRGB dif {0, 0, 0};
    sRGB spc {0, 0, 0};
    if(!shadow) {
        dif = shape_color * difs;
        spc = sRGB(255, 255, 255) * spcs;
    }
    
    Ray refl_ray {
        .pos = r.point_at_time(closest_t),
        .vel = r.vel.reflect_off(closest_ray.vel)
    };
    refl_ray = refl_ray.ray_at_time(REFL_EPSILON);
    
    sRGB ref = this->ray_color_helper(refl_ray, depth + 1) * refl;

    // std::cout << "ambs: " << ambs << std::endl;
    // std::cout << "difs: " << difs << std::endl;
    // std::cout << "spcs: " << spcs << std::endl;
    // std::cout << "amb: " << amb << std::endl;
    // std::cout << "dif: " << amb << std::endl;
    // std::cout << "spc: " << spc << std::endl;
    // std::cout << "ref: " << ref << std::endl;

    return amb + dif + spc + ref;
}

sRGB Scene::ray_color(Ray r) const{
    return this->ray_color_helper(r, 0);
}

float Scene::ambient_strength(float refl) const {
    return this->ambient * (1 - refl);
}

float Scene::diffuse_strength(Ray col, float refl) const {
    // I think it's not mathematically correct that the reflectivity factor
    // should be multiplied twice like this, but it's what the spec says.
    float amb = this->ambient_strength(refl);
    Vector lt = this->light_pos - col.pos;
    // TODO(?): add "realistic" lighting falloff by dividing by lt.length_squared()
    return (1 - amb) * (1 - refl) * std::max(0.0f, col.vel.dot(lt.normalized()));
}

float Scene::specular_strength(Ray col, Vector dir) const {
    Vector lt = this->light_pos - col.pos;
    Vector half = (lt.normalized() - dir.normalized()).normalized();
    return this->specular_intensity *
        std::pow(std::max<float>(0, half.dot(col.vel.normalized())), this->specular_power);
}

void Scene::add_shape(std::unique_ptr<Shape> &&s) {
    this->shapes.push_back(std::move(s));
}

sRGB Scene::get_pixel(int x, int y) const {
    return this->ray_color(this->camera.make_ray(x, y));
}
